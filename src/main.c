#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "draw.h"
#include "constants.h"



int main()
{
	Display *display = XOpenDisplay(NULL);

	if (display == NULL) {
		fprintf(stderr, "ERROR: Failed to Open X Display");
		exit(1);
	}

	float A = 0;
	float B = 0;

	Window window = XCreateSimpleWindow(
			display, 
			XDefaultRootWindow(display), 
			0, 0, // X and Y coordinates
			WIDTH, HEIGHT,  // Width and Height
			0, 0, 0); // border width, border, background

	XMapWindow(display, window);

	XSelectInput(display, window, KeyPressMask | EnterWindowMask | ExposureMask);	

	Atom wm_delete_window = XInternAtom(display, "WM_DELETE_WINDOW", False);
	XSetWMProtocols(display, window, &wm_delete_window, 1);

	XWindowAttributes wa = {0};
	XGetWindowAttributes(display, window, &wa);

	char * data = calloc(4*WIDTH*HEIGHT, sizeof(char));
	clear((int *) data, WIDTH, HEIGHT);

	XImage * image = XCreateImage(display, 
			wa.visual,
			wa.depth,
			ZPixmap,
			0,
			data,
			WIDTH,
			HEIGHT,
			32,
			WIDTH * 4);

	printf("Image: %p\n", image);
	
	GC gc = XCreateGC(display, window, 0, NULL);

	XPutImage(display, window, gc, image, 
			0, 0, 
			0, 0,
			WIDTH, 
			HEIGHT);

	XSync(display, False);

	char quit = 0;

	int xpos, ypos;
	unsigned int mask;
	Window root_return, child_return;
	int rootx, rooty, winx, winy;

	ModeType drawMode = MODE_PENCIL;

	XWindowAttributes windowAttributes;
	int windowWidth, windowHeight;

	int ypos_prev = 0, xpos_prev = 0;
	while (!quit) {
		while (XPending(display) > 0) {

			XEvent event = {0};
			XNextEvent(display, &event);

			switch (event.type) {
				case Expose: 
					{
						if (XGetWindowAttributes(display, window, &windowAttributes) == 0) {
							printf("Could not get window attributes\n");
							return 1;
						}
						windowWidth = windowAttributes.width;
						windowHeight = windowAttributes.height;
					} break;

				case KeyPress: 
					{
					char buffer[32];
						int len = XLookupString(&event.xkey, buffer, sizeof(buffer), NULL, NULL);
						buffer[len] = '\0';

					if (!(strcmp(buffer, "c"))) { clear((int *) image->data, WIDTH, HEIGHT);}
					if (!(strcmp(buffer, "n"))) { draw_border((int *) image->data, WIDTH, HEIGHT); }
					if (!(strcmp(buffer, "l"))) {drawMode = MODE_LINE;}
					if (!(strcmp(buffer, "p"))) {drawMode = MODE_PENCIL;}
					if (!(strcmp(buffer, "d"))) {drawMode = MODE_DRAG;}
					if (!(strcmp(buffer, "i"))) {drawMode = MODE_IDLE;}
					if (!(strcmp(buffer, "a"))) {A += 0.08;}
					if (!(strcmp(buffer, "b"))) {B -= 0.08;}
					
					
					} break;

				case EnterNotify: 
				   {
					printf("Focus\n");
				   } break;

				case ClientMessage:
				   {
					   if ((Atom) event.xclient.data.l[0] == wm_delete_window) {
						   printf("Closing\n");
						   quit = 1;
					   }
				   } break;

			} 
		}

		XQueryPointer(
				display, 
				window,
				&root_return,
				&child_return,
				&rootx,
				&rooty,
				&xpos,
				&ypos,
				&mask);

		if (
				(xpos > 0 && xpos < HEIGHT) && 
				(ypos > 0 && ypos < HEIGHT) &&
				(mask & 0x100)
		   )
		{
			switch (drawMode) {
				case MODE_PENCIL: {
									XPutPixel(image, xpos, ypos, 0xFF0000FF);
								} break;

				case MODE_LINE: {
									printf("Line Draw\n");
						} break;

				case MODE_DRAG: {
						float x_vec = xpos_prev - xpos ;
						float y_vec = ypos_prev - ypos;

						xpos_prev = xpos;
						ypos_prev = ypos;

						A += y_vec/100;
						B += x_vec/100;
					} break;

			}
		}

		if (drawMode == MODE_IDLE) {
			A += 0.03;
			B += 0.03;
		}

		render_donut((int *) image->data, A, B);

		XPutImage(display, window, gc, image, 
				// windowWidth/2, windowHeight/2, 
				0, 0, 
				0, 0,
				WIDTH, 
				HEIGHT);


		// A += 0.01;
		// B += 0.01;

		if (A > 6.3) {
			A = 0;
		}

		if (B > 6.3) {
			B = 0;
		}

		clear((int * )image->data, WIDTH, HEIGHT);

	}

	XCloseDisplay(display);
	
	return 0;
}
