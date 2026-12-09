#ifndef ANDGDI_H
#define ANDGDI_H

#ifndef true
#define true 1
#define false 0
#endif

#ifndef NULL
#define NULL 0
#endif

// We need outb to talk to VGA hardware
void outb(unsigned short port, unsigned char data);

unsigned char inb(unsigned short port);

// The functions kernel.c is allowed to call
void init_gui();

enum {
    COL_BLACK       = 0,
    COL_BLUE        = 1,
    COL_GREEN       = 2,
    COL_CYAN        = 3,
    COL_RED         = 4,
    COL_PURPLE      = 5,
    COL_BROWN       = 6,
    COL_LIGHT_GRAY  = 7,
    COL_GRAY        = 8,
    COL_LIGHT_BLUE  = 9,
    COL_LIGHT_GREEN = 10,
    COL_LIGHT_CYAN  = 11,
    COL_LIGHT_RED   = 12,
    COL_MAGENTA     = 13,
    COL_YELLOW      = 14,
    COL_WHITE       = 15,
    COL_DARK_GRAY = 19,
};   

void exit_gui();
void draw_rectangle(int x, int y, int w, int h, _Bool isFilled, unsigned char borderColor, unsigned char fillColor);
void draw_circle(int x, int y, int r, _Bool isFilled, unsigned char borderColor, unsigned char fillColor);   
void clear_graphics();

void draw_char(char c, int x, int y, unsigned char color);
void draw_string(const char *str, int start_x, int y, unsigned char color);
void draw_blinker(int x, int y, unsigned char color);

#endif