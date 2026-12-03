#ifndef ANDGDI_H
#define ANDGDI_H

#ifndef true
#define true 1
#define false 0
#endif   

// We need outb to talk to VGA hardware
void outb(unsigned short port, unsigned char data);

unsigned char inb(unsigned short port);

// The functions kernel.c is allowed to call
void init_gui();
void exit_gui();
void draw_rectangle(int x, int y, int w, int h, _Bool isFilled, unsigned char borderColor, unsigned char fillColor);
void draw_circle(int x, int y, int r, _Bool isFilled, unsigned char borderColor, unsigned char fillColor);   
void clear_graphics();

void draw_char(char c, int x, int y, unsigned char color);
void draw_string(const char *str, int start_x, int y, unsigned char color);
void draw_blinker(int x, int y, unsigned char color);

#endif