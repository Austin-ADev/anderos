#include "andgdi.h"
#include "font.h"


static Framebuffer fb;

void init_gui(Framebuffer f) {
    fb = f;
    clear_graphics();
}

void exit_gui() { }   

// Utils

// The function name TELLS you 
void draw_pixel(int x, int y, unsigned int color) {
    if (x >= 0 && x < (int)fb.width && y >= 0 && y < (int)fb.height)
        fb.pixels[y * (fb.pitch / 4) + x] = color;
}

unsigned int get_pixel(int x, int y) {
    if (x >= 0 && x < (int)fb.width && y >= 0 && y < (int)fb.height)
        return fb.pixels[y * (fb.pitch / 4) + x];
    return 0;
}

unsigned int fb_width(void) { return fb.width; }
unsigned int fb_height(void) { return fb.height; }   

// Print out character
void draw_char(char c, int x, int y, unsigned int color) {
    for (int row = 0; row < 8; row++) {
        unsigned char row_data = font8x8_basic[(int)c][row];
        for (int col = 0; col < 8; col++) {
            if ((row_data >> (7 - col)) & 1) {
                fb.pixels[((y + row) * (fb.pitch / 4)) + (x + col)] = color;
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
    unsigned int cols = fb.pitch / 4;
    for (unsigned int y = 0; y < fb.height; y++)
        for (unsigned int x = 0; x < cols; x++)
            fb.pixels[y * cols + x] = 0;
}   

void draw_rectangle(int x, int y, int w, int h, _Bool isFilled, unsigned int borderColor, unsigned int fillColor) {
    for (int current_y = y; current_y < y + h; current_y++) {
        for (int current_x = x; current_x < x + w; current_x++) {
            if (current_x >= 0 && current_x < (int)fb.width && current_y >= 0 && current_y < (int)fb.height) {
                int is_border = (current_y == y || current_y == y + h - 1 || current_x == x || current_x == x + w - 1);
                if (is_border) {
                    fb.pixels[(current_y * (fb.pitch / 4)) + current_x] = borderColor;
                } else if (isFilled) {
                    fb.pixels[(current_y * (fb.pitch / 4)) + current_x] = fillColor;
                }
            }
        }
    }
}

void draw_circle(int x, int y, int r, _Bool isFilled, unsigned int borderColor, unsigned int fillColor) {
    for (int current_y = y - r; current_y <= y + r; current_y++) {
        for (int current_x = x - r; current_x <= x + r; current_x++) {
            int dist_sq = (current_x - x) * (current_x - x) + (current_y - y) * (current_y - y);
            if (current_x >= 0 && current_x < (int)fb.width && current_y >= 0 && current_y < (int)fb.height) {
                if (dist_sq <= r * r && dist_sq >= (r - 1) * (r - 1)) {
                    fb.pixels[(current_y * (fb.pitch / 4)) + current_x] = borderColor;
                } else if (isFilled && dist_sq <= (r - 1) * (r - 1)) {
                    fb.pixels[(current_y * (fb.pitch / 4)) + current_x] = fillColor;
                }
            }
        }
    }
}   