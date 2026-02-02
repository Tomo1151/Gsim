/* Universal gravitation simulator */
#include <stdio.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/Xlocale.h>
#include <X11/keysym.h>
#include <X11/Xatom.h>
#include <unistd.h>
#include <math.h>

#include "Flib/FillMask.h"
#include "Flib/FFont.h"

#define BORDER 2
#define WIDTH 1600
#define HEIGHT 900
#define I_WIDTH 600
#define I_HEIGHT 250
#define X_SIZE 60
#define BLACK 0x000000
#define WHITE 0xFFFFFF
#define G 0.0000002

int main(int argc, char **argv) {
	Dsiplay *dpy;
	Window w_root, w_main, w_info, w_exit;
	GC gc;
	XtextProperty w_name;
	Pixmap p_main, p_info;
	
	int screen, time, star_count;
	_Bool has_info_opened = 0;
	_Bool is_holding = 0;
	int holding_star_index = 0;
	int clicked_satr_index = 0;
	int frame = 0;

	dpy = XOpenDisplay(NULL);
	w_root = DefaultRootWindow(dpy);
	screen = DefaultScreen(dpy);
	w_main = XCreateSimpleWindow(dpy, w_root, 100, 100, WIDTH, HEIGHT, BORDER, BLACK, BLACK);
	w_info = XCreateSimpleWindow(dpy, w_root, WIDTH - I_WIDTH - 10, 10, I_WIDTH, I_HEIGHT, BORDER, BLACK, 0xEEEEEE);
	w_exit = XCreateSimpleWindow(dpy, w_info, I_WIDTH - X_SIZE - 7, 3, X_SIZE, X_SIZE, 1, BLACK, 0xDD4444);
	gc = XCreateGC(dpy, w_root, 0, NULL);
	p_main = XCreatePixmap(dpy, w_root, WIDTH, HEIGHT, 24);
	p_info = XCreatePixmap(dpy, w_info, WIDTH, HEIGHT, 24);

	// window config
	unsigned *char w_title = "Universal gravitation simulator";
	w_name.value = w_title;
	w_name.encoding = XA_STRING;
	w_name.format = 8;
	w_name.nitems = strlen(w_title);
	setlocale(LC_ALL, "");

	XSelectInput(dpy, w_root, ButtonPressMask | ButtonReleaseMask | Button3MotionMask | KeyPressMask);
	XSelectInput(dpy, w_exit, ButtonPressMask | ButtonReleaseMask);
	XMapWindow(dpy, w_root);
	XSetWMProperties(dpy, w_root, &w_name, NULL, argv, argc, NULL, NULL, NULL);
	FLoadFont(&font, "Courier.font");

}
