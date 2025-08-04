#include "draw.h"
#include "constants.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

const float K2 = 10;
const float K1 = WIDTH * K2 * 3/(8*(R1 + R2));

const float theta_spacing = 0.003;
const float phi_spacing = 0.004;

const int pix_brightness[7] = {
	0xFBFBFBAA, // White (R=255, G=255, B=255) → brightest
	0x00FFFFF0, // Yellow (R=255, G=255, B=0)
	0x00FF0000, // Red (R=255, G=0, B=0)
	0x0000FF00, // Green (R=0, G=255, B=0)
	0x000000FF, // Blue (R=0, G=0, B=255)
	0x00000088, // Dark Blue
	0x00000000  // Black (R=0, G=0, B=0) → darkest
};

int lt_group(float z, float * zbuffer, int xp, int yp) {
	if ((z < zbuffer[xp + yp * WIDTH])
			// | (z < zbuffer[xp - 1 + yp * WIDTH])
			// | (z < zbuffer[xp + 1 + yp * WIDTH])
			// | (z < zbuffer[xp + (yp - 1) * WIDTH])
			// | (z < zbuffer[xp + (yp + 1) * WIDTH])
			) return 0;
	return 1;
}

void clear(int * data, int width, int height) {
	for (int i = 0; i < width*height/2; i += 1) {
		data[i] = 0x0000FFFF;
	}
	for (int i = width*height/2; i < width*height; i += 1) {
		data[i] = 0x00FFFFFF;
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


void render_donut(int *data, float A, float B) {

	float cos_A = cos(A);
	float sin_A = sin(A);
	float cos_B = cos(B);
	float sin_B = sin(B);

	float * zbuffer = calloc(WIDTH*HEIGHT, sizeof(float));

	for (float theta = 0; theta < 2*M_PI; theta += theta_spacing) {
		float cos_theta = cos(theta);
		float sin_theta = sin(theta);

		float circ_x = R2 + R1*cos_theta; // x coord
		float circ_y = R1*sin_theta; // y coord

		for (float phi=0 ; phi < 2*M_PI; phi += phi_spacing) {
			float cos_phi = cos(phi);
			float sin_phi = sin(phi);

			float x = circ_x * (cos_B*cos_phi + sin_A*sin_B*sin_phi) - circ_y*cos_A*sin_B;
			float y = circ_x * (sin_B*cos_phi - sin_A*cos_B*sin_phi) + circ_y*cos_A*cos_B;
			float z = K2 + cos_A * circ_x * sin_phi + circ_y * sin_A;
			float ooz = 1/z;

			int xp = (int) (((float) WIDTH)/2) + K1*ooz*x;
			int yp = (int) (((float) HEIGHT)/2) - K1*ooz*y;

			float L = cos_phi * cos_theta * sin_B - cos_A * cos_theta * sin_phi - 
				sin_A * sin_theta + cos_B * (cos_A * sin_theta - cos_theta * sin_A * sin_phi);
			L *= 8;
			if (L > 0) {
				if (lt_group(ooz, zbuffer, xp, yp)) {
					zbuffer[xp + yp * WIDTH] = ooz;

					data[xp + yp * WIDTH] = pix_brightness[(int) L];
					
				}	
			} 

			
		}

	}

	free(zbuffer);
}
