// Copyright (C) 2026 Austin ADev
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.   

#ifndef ANDGDI_H
#define ANDGDI_H

#ifndef true
#define true 1
#define false 0
#endif

#ifndef NULL
#define NULL 0
#endif

typedef struct {
    volatile unsigned int *pixels;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
} Framebuffer;

enum {
    COL_BLACK       = 0x00000000,
    COL_BLUE        = 0x000000FF,
    COL_GREEN       = 0x0000FF00,
    COL_CYAN        = 0x0000FFFF,
    COL_RED         = 0x00FF0000,
    COL_PURPLE      = 0x00FF00FF,
    COL_BROWN       = 0x00804000,
    COL_LIGHT_GRAY  = 0x00C0C0C0,
    COL_SLIGHTLY_DARKER_THAN_LIGHT_GRAY = 0x009a9898,
    COL_GRAY        = 0x00808080,
    COL_LIGHT_BLUE  = 0x008080FF,
    COL_LIGHT_GREEN = 0x0080FF80,
    COL_LIGHT_CYAN  = 0x0080FFFF,
    COL_LIGHT_RED   = 0x00FF8080,
    COL_MAGENTA     = 0x00FF80FF,
    COL_YELLOW      = 0x00FFFF00,
    COL_WHITE       = 0x00FFFFFF,
    COL_DARK_GRAY   = 0x00404040,
    COL_COOL_TEAL   = 0x0000AAAA,
};  

void init_gui(Framebuffer fb);
void clear_graphics();
void swap_buffers();

void draw_pixel(int x, int y, unsigned int color);   
void draw_char(char c, int x, int y, unsigned int color);
void draw_string(const char *str, int start_x, int y, unsigned int color);
void draw_blinker(int x, int y, unsigned int color);
void draw_rectangle(int x, int y, int w, int h, _Bool isFilled, unsigned int borderColor, unsigned int fillColor);
void draw_circle(int x, int y, int r, _Bool isFilled, unsigned int borderColor, unsigned int fillColor);

void draw_pixel(int x, int y, unsigned int color);
unsigned int get_pixel(int x, int y);
unsigned int fb_width(void);
unsigned int fb_height(void);   

#endif   