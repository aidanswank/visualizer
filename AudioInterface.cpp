#include "AudioInterface.h"

AudioInterface::AudioInterface()
{
    PaError err;
    err = Pa_Initialize();
    if( err != paNoError ) {
        printf("init err\n");
    }
}

AudioInterface::~AudioInterface()
{
//	printf("audio interface shutting down\n");
    PaError err;
    err = Pa_Terminate();
    if( err != paNoError ) { printf("error closing\n"); }

}

void AudioInterface::set_param(bool is_capture, int dev_id)
{
    const PaDeviceInfo* device_info = Pa_GetDeviceInfo( dev_id );
    PaStreamParameters &param = is_capture ? input_parameters : output_parameters;

    // bzero( &param, sizeof( param ) ); //not necessary if you are filling in all the fields
    param.channelCount              = is_capture ? device_info->maxInputChannels : device_info->maxOutputChannels;
    param.device                    = dev_id;
    param.hostApiSpecificStreamInfo = NULL;
    param.sampleFormat              = paFloat32 | paNonInterleaved;
    param.suggestedLatency          = is_capture ? device_info->defaultLowInputLatency : device_info->defaultLowOutputLatency; /** Default latency values for interactive performance. */
    param.hostApiSpecificStreamInfo = NULL; //See you specific host's API docs for info on using this field 
}

void AudioInterface::try_params()
{
    PaError err;
    // check if format is supported
    // remember laptop mic is MONO! if wrong channel count will fail
    err = Pa_IsFormatSupported( &input_parameters, &output_parameters, sample_rate );
    if( err == paFormatIsSupported )
    {
        printf( "Hooray! audio format is supported\n");
    }
    else
    {
        printf("Too Bad. audio format is not supported\n");
    }
}

void AudioInterface::init_devices(int p_sample_rate, int p_buffer_size, int input_device_id, int output_device_id)
{
    sample_rate = p_sample_rate;
    buffer_size = p_buffer_size;
    PaError err;

    set_param(true,input_device_id);
    set_param(false,output_device_id);

    try_params();
}

void AudioInterface::scan_devices()
{
    device_infos.clear();
    input_device_names.clear();
    output_device_names.clear();
    
    int numDevices;
    numDevices = Pa_GetDeviceCount();
    if( numDevices < 0 )
    {
        printf( "ERROR: Pa_CountDevices returned 0x%x\n", numDevices );
        // err = numDevices;
    }

    const PaDeviceInfo *deviceInfo;
    for( int i=0; i<numDevices; i++ )
    {
        deviceInfo = Pa_GetDeviceInfo( i );
        device_infos.push_back(*deviceInfo);
        // Print the device information using printf
        printf("%d ~ %s\nDefault Sample Rate: %.2f\nMax Inputs: %d\nMax Outputs: %d\n",
            i,
            deviceInfo->name,
            deviceInfo->defaultSampleRate,
            deviceInfo->maxInputChannels,
            deviceInfo->maxOutputChannels);

        if (deviceInfo->maxInputChannels > 0) {
            input_device_names.push_back(deviceInfo->name); // Store the concatenated result

            input_ids[deviceInfo->name] = i;
        }

        if (deviceInfo->maxOutputChannels > 0) {
            // char sampleRateStr[50]; // buffer to hold the sample rate string
            // snprintf(sampleRateStr, sizeof(sampleRateStr), "%.2f", deviceInfo->defaultSampleRate); // convert to string, limit to 2 decimal places
            
            // // Create a buffer large enough to hold both the name and the sample rate
            // char fullName[200]; // Ensure this is large enough for the concatenated result
            // snprintf(fullName, sizeof(fullName), "%s %s", deviceInfo->name, sampleRateStr); // Concatenate using snprintf
            
            // Add to the output vector
            output_device_names.push_back(deviceInfo->name); // Store the concatenated result

            output_ids[deviceInfo->name] = i;
        }

    }
}

bool AudioInterface::turn_on(PaStreamCallback* callback)
{
    // PaStreamCallback
    PaError err;

    err = Pa_OpenStream(&stream,
                &input_parameters,
                &output_parameters,
                sample_rate,
                buffer_size,
                paNoFlag, //flags that can be used to define dither, clip settings and more
                callback, //your callback function
                (void*)this ); //data to be passed to callback. In C++, it is frequently (void *)this
//don't forget to check errors!

    err = Pa_StartStream( stream );

    if( err != paNoError ) {
        return false;
        printf("failed to open portaudio stream! %i\n",err);
    } else {
        printf("open stream\n");
        return true;
    };
}

bool AudioInterface::close_stream()
{
    PaError err;
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        std::cerr << "Failed to close PortAudio stream" << std::endl;
            return 0;
    }
    return 1;
}
