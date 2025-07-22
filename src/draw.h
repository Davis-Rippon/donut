#ifndef DRAW_H
#define DRAW_H
void clear(int * data, int width, int height);
void draw_border(int *data, int width, int height);
void render_donut(int * data, int R1, int R2);

typedef enum {
	MODE_LINE,
	MODE_PENCIL
} ModeType;

#endif
