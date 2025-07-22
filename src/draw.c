#include "draw.h"
#include "constants.h"

void clear(int * data, int width, int height) {
	for (int i = 0; i < width*height; i += 1) {
		data[i] = 0x00000000;
	}
}

void draw_border(int *data, int width, int height) {
    int white = 0xFFFFFFFF;

    int *top = data;
    int *bottom = data + (height - 1) * width;

    for (int x = 0; x < width; ++x) {
        top[x] = white;
        bottom[x] = white;
    }

    for (int y = 1; y < height - 1; ++y) {
        data[y * width] = white;                  
        data[y * width + (width - 1)] = white;   
    }
}

void render_donut(int *data, int R1, int R2) {
	for (int i = 0; i < WIDTH*HEIGHT; ++i) {
		data[i] = 0;
	}
}
