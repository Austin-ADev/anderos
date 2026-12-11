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

#include "andgdi.h"
#include "font.h"


#define MAX_WIDTH 1920
#define MAX_HEIGHT 1080

static Framebuffer fb;
static Framebuffer back_fb;
static unsigned int back_buffer[MAX_WIDTH * MAX_HEIGHT]; 

void init_gui(Framebuffer f) {
    // Assign screen specs to var
    fb = f;
    
    // Read the var, and calculate stuff
    back_fb.pixels = back_buffer;
    back_fb.width = f.width;
    back_fb.height = f.height;
    back_fb.pitch = f.width * 4;
    
    clear_graphics();
}

void swap_buffers() {
    unsigned int screen_pitch = fb.pitch / 4; // Pitch in 32-bit pixels
    
    for (unsigned int y = 0; y < fb.height; y++) {
        for (unsigned int x = 0; x < fb.width; x++) {
            // Read from our tightly packed back buffer
            unsigned int color = back_buffer[y * fb.width + x];
            
            // Write to the screen (which might have padding at the end of the row)
            fb.pixels[y * screen_pitch + x] = color;
        }
    }
}

void exit_gui() { }   

// Utils

// The function name TELLS you 
void draw_pixel(int x, int y, unsigned int color) {
    if (x >= 0 && x < (int)back_fb.width && y >= 0 && y < (int)back_fb.height)
    back_fb.pixels[y * (back_fb.pitch / 4) + x] = color;
}

unsigned int get_pixel(int x, int y) {
    if (x >= 0 && x < (int)back_fb.width && y >= 0 && y < (int)back_fb.height)
        return back_fb.pixels[y * (back_fb.pitch / 4) + x];
    return 0;
}

unsigned int fb_width(void) { return back_fb.width; }
unsigned int fb_height(void) { return back_fb.height; }   

// Print out character
void draw_char(char c, int x, int y, unsigned int color) {
    for (int row = 0; row < 8; row++) {
        unsigned char row_data = font8x8_basic[(int)c][row];
        for (int col = 0; col < 8; col++) {
            if ((row_data >> (7 - col)) & 1) {
                
                // 1. Calculate the exact pixel position
                int sx = x + col;
                int sy = y + row;

                // 2. Check if it's inside the screen
                if (sx >= 0 && sx < (int)fb_width() && sy >= 0 && sy < (int)fb_height()) {
                    back_fb.pixels[(sy * (back_fb.pitch / 4)) + sx] = color;
                } 
            }
        }
    }
}

// Print out string of characters
void draw_string(const char *str, int start_x, int y, unsigned int color) {
    int offset = 0;

    while(*str != '\0') {
        // Print current character
        draw_char(*str, start_x + offset, y, color);
        // Set the offset so we don't print over the last character
        offset += 8;
        // Increment to the next character in the string
        str++;
    }
}

void draw_blinker(int x, int y, unsigned int color) {
    draw_rectangle(x, y, 8, 2, true, color, color);
}


void clear_graphics() {
    unsigned int cols = back_fb.pitch / 4;
    for (unsigned int y = 0; y < back_fb.height; y++)
        for (unsigned int x = 0; x < cols; x++)
            back_fb.pixels[y * cols + x] = 0;
}   

void draw_rectangle(int x, int y, int w, int h, _Bool isFilled, unsigned int borderColor, unsigned int fillColor) {
    for (int current_y = y; current_y < y + h; current_y++) {
        for (int current_x = x; current_x < x + w; current_x++) {
            if (current_x >= 0 && current_x < (int)back_fb.width && current_y >= 0 && current_y < (int)back_fb.height) {
                int is_border = (current_y == y || current_y == y + h - 1 || current_x == x || current_x == x + w - 1);
                if (is_border) {
                    back_fb.pixels[(current_y * (back_fb.pitch / 4)) + current_x] = borderColor;
                } else if (isFilled) {
                    back_fb.pixels[(current_y * (back_fb.pitch / 4)) + current_x] = fillColor;
                }
            }
        }
    }
}

void draw_circle(int x, int y, int r, _Bool isFilled, unsigned int borderColor, unsigned int fillColor) {
    for (int current_y = y - r; current_y <= y + r; current_y++) {
        for (int current_x = x - r; current_x <= x + r; current_x++) {
            int dist_sq = (current_x - x) * (current_x - x) + (current_y - y) * (current_y - y);
            if (current_x >= 0 && current_x < (int)back_fb.width && current_y >= 0 && current_y < (int)back_fb.height) {
                if (dist_sq <= r * r && dist_sq >= (r - 1) * (r - 1)) {
                    back_fb.pixels[(current_y * (back_fb.pitch / 4)) + current_x] = borderColor;
                } else if (isFilled && dist_sq <= (r - 1) * (r - 1)) {
                    back_fb.pixels[(current_y * (back_fb.pitch / 4)) + current_x] = fillColor;
                }
            }
        }
    }
}   