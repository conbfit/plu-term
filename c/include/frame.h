
#ifndef FRAME_H
#define FRAME_H

Frame* init_frame(int cols, int rows);
Frame* init_frame_screen();
void get_terminal_size(int* cols, int* rows);
void fill_frame(Frame* f, char* s);
void disp_frame(Frame* f);

#endif

