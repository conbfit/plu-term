#include <sys/ioctl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
	/**
		Creates a frame, which stores a framebuffer and its dimensions
		To get the string in the cell at row r, col c, use framebuffer[r * cols + c]
	**/

	int rows;
	int cols;
	const char **framebuffer;
} Frame;

void get_terminal_size(int* cols, int* rows) {
	/**
		Write the size of the current terminal to two provided ints
	**/

	struct winsize win;

	memset(&win, 0, sizeof(win));

	ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);

	*rows = win.ws_row;
	*cols = win.ws_col;
}

Frame* init_frame(int cols, int rows) {
	/**
		Initialize an empty frame of specified dimensions
	**/

	Frame *f = malloc(sizeof(Frame));
	f->rows = rows;
	f->cols = cols;
	f->framebuffer = malloc(rows * cols * sizeof(const char*));
	return f;
}

Frame* init_frame_screen() {
	/**
		Initialize an empty frame with size of the current terminal
	**/

	int cols, rows;
	get_terminal_size(&cols, &rows);
	Frame* f = init_frame(cols, rows);
	return f;
}

void fill_frame(Frame* f, char* s) {
	/**
		Fill frame with specified string in each cell
	**/

	for (int i = 0; i < f->rows * f->cols; i++) {
		f->framebuffer[i] = s;
	}
}

void disp_frame(Frame* f) {
	/*
		Display the given frame
	*/

	for (int r = 0; r < f->rows; r++) {
		for (int c = 0; c < f->cols; c++) {
			printf("%s",f->framebuffer[r * f->cols + c]);
		}
		printf("\n");
	}
}


/**
	TEST FUNCTIONS & MAIN FUNCTION
**/

void test_screensize() {
	int cols, rows;
	get_terminal_size(&cols, &rows);
	printf("Size: %d cols x %d rows\n",cols,rows);
}

void test_framefill() {
	Frame* f = init_frame_screen();
	fill_frame(f,"x");
	disp_frame(f);
}

int main() {

	printf("test_screensize:\n");
	test_screensize();
	
	printf("test_framefill:\n");
	test_framefill();

	return 0;
}
