#ifndef DRAW_H
#define DRAW_H
void clear(int * data, int width, int height);
void draw_border(int *data, int width, int height);
void render_donut(int * data, float A, float B);
int lt_group(float z, float * zbuffer, int xp, int yp);

typedef enum {
	MODE_LINE,
	MODE_PENCIL,
	MODE_DRAG,
	MODE_IDLE
} ModeType;

#endif
