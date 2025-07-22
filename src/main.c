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

	while (!quit) {
		while (XPending(display) > 0) {

			XEvent event = {0};
			XNextEvent(display, &event);

			switch (event.type) {
				case Expose: 
					{
				   XPutImage(display, window, gc, image, 
						   0, 0, 
						   0, 0,
						   WIDTH, 
						   HEIGHT);
					} break;

				case KeyPress: 
					{
					char buffer[32];
						int len = XLookupString(&event.xkey, buffer, sizeof(buffer), NULL, NULL);
						buffer[len] = '\0';

					if (!(strcmp(buffer, "c"))) { clear((int *) image->data, WIDTH, HEIGHT);}
					if (!(strcmp(buffer, "b"))) { draw_border((int *) image->data, WIDTH, HEIGHT); }
					if (!(strcmp(buffer, "l"))) {drawMode = MODE_LINE;}
					if (!(strcmp(buffer, "p"))) {drawMode = MODE_PENCIL;}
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
			}
		}

		render_donut(image->data, R1, R2);

		XPutImage(display, window, gc, image, 
				0, 0, 
				0, 0,
				WIDTH, 
				HEIGHT);

	}

	XCloseDisplay(display);
	
	return 0;
}
