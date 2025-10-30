#include <stdio.h>
#include "AudioInterface.h"
#include "ws2812-rpi.h"

// // Global NeoPixel strip
// NeoPixel* strip;
// const unsigned int NUM_LEDS = 30;

// float current_signal_level = 0.0f;
// float signal_scale = 2.0f;

// void draw_lights()
// {
//     // smoothed_level = lerp(smoothed_level, current_signal_level, 0.1f)   ;
//     // int leds_on = (smoothed_level*2) * NUM_LEDS;
//     int leds_on = (current_signal_level*signal_scale) * NUM_LEDS;
//     if (leds_on > NUM_LEDS) leds_on = NUM_LEDS;

//     for (unsigned int i = 0; i < NUM_LEDS; i++) {
//         if (i < leds_on)
//             strip->setPixelColor(i, 0, 255, 0);
//         else
//             strip->setPixelColor(i, 0, 0, 0);
//     }

//     strip->show();
// }

NeoPixel* strip;
const unsigned int NUM_LEDS = 60;
float current_signal_level = 0.0f;
float signal_scale = 1.0f;

float history[NUM_LEDS] = {0}; // One value per LED
int history_index = 0;

void draw_lights() {
    history[history_index] = current_signal_level * signal_scale;
    history_index = (history_index + 1) % NUM_LEDS; // inc by one with wrap-around
    
    for (unsigned int i = 0; i < NUM_LEDS; i++) {

        int buffer_pos = (history_index + i) % NUM_LEDS;
        float level = history[buffer_pos];
        
        if (level > 1.0f) level = 1.0f;
        
        int brightness = (int)(level * 255);
        strip->setPixelColor(i, 0, brightness, 0);
    }
    
    strip->show();
}

#define BUFFER_SIZE 512 * 2
// float sample_buffer[BUFFER_SIZE];

int audio_callback(const void* inputBuffer, void* outputBuffer,
                   unsigned long framesPerBuffer,
                   const PaStreamCallbackTimeInfo* timeInfo,
                   PaStreamCallbackFlags statusFlags,
                   void* userData)
{
    float** out = (float**)outputBuffer;
    const float** in = (const float**)inputBuffer;

    for (int i = 0; i < framesPerBuffer; i++)
    {
        float input = in[0][i];
        current_signal_level = fabs(input);
        // sample_buffer[i] = input;
        out[0][i] = input;
        out[1][i] = input;
    }

    return 0;
}

int main()
{
    /*
    2 ~ KT USB Audio: - (hw:2,0)
    Default Sample Rate: 48000.00
    Max Inputs: 1
    Max Outputs: 2
    */
    AudioInterface audio_interface;
    audio_interface.scan_devices();
    audio_interface.init_devices(48000, BUFFER_SIZE, 2, 2);

    if(!audio_interface.turn_on(audio_callback))
    {
        printf("failed to turn on audio device!!!\n");
    }


    // Initialize LED strip
    strip = new NeoPixel(NUM_LEDS);
    strip->setBrightness(0.5);

    while (true) {
        draw_lights();
        // usleep(100000); // small delay
    }

    return 0;
}
