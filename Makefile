build:
	g++ ws28128-rpi/ws2812-rpi.cpp AudioInterface.cpp -I./ws28128-rpi main.cpp -o visualizer -lrt -lportaudio -lm