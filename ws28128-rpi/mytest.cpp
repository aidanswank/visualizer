#include "ws2812-rpi.h"
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>

#define MAX 80
#define PORT 8080
#define SA struct sockaddr

struct Color { unsigned char r, g, b, a; };

// Global NeoPixel strip
NeoPixel* strip;
const unsigned int NUM_LEDS = 30;

// Function to handle client messages
void handle_client(int connfd)
{
    char buff[MAX];
    bzero(buff, sizeof(buff));

    // Read message from client
    int n = read(connfd, buff, sizeof(buff));
    if (n <= 0) return;

    printf("Received raw data from client\n");

    if (n >= sizeof(Color)) {
        // Cast to Color struct
        Color* color = (Color*)buff;
        printf("Received Color - R: %d, G: %d, B: %d, A: %d\n", color->r, color->g, color->b, color->a);

        // Set all LEDs to received color
        for (unsigned int i = 0; i < NUM_LEDS; i++) {
            strip->setPixelColor(i, color->r, color->g, color->b);
        }
        strip->show();
    }

    // Simple response
    strcpy(buff, "ok");
    write(connfd, buff, strlen(buff) + 1);
}

int main()
{
    // Initialize LED strip
    strip = new NeoPixel(NUM_LEDS);
    strip->setBrightness(0.5);

    // Initialize TCP server
    int sockfd, connfd;
    struct sockaddr_in servaddr, cli;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) { perror("socket"); exit(EXIT_FAILURE); }
    printf("Socket created\n");

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (SA*)&servaddr, sizeof(servaddr)) != 0) { perror("bind"); exit(EXIT_FAILURE); }
    printf("Socket bound\n");

    if (listen(sockfd, 5) != 0) { perror("listen"); exit(EXIT_FAILURE); }
    printf("Server listening on port %d\n", PORT);

    socklen_t len = sizeof(cli);
    connfd = accept(sockfd, (SA*)&cli, &len);
    if (connfd < 0) { perror("accept"); exit(EXIT_FAILURE); }
    printf("Client connected\n");

    // Main loop: receive color updates
    while (true) {
        handle_client(connfd);
        usleep(10000); // small delay
    }

    // printf("shutting down\n");
    // // clear all leds on exit
    // for (unsigned int i = 0; i < NUM_LEDS; i++) {
    //     strip->setPixelColor(i,0,0,0);
    // }
    // strip->show();

    // Cleanup
    close(connfd);
    close(sockfd);
    delete strip;

    return 0;
}
