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

#include "mouse.h"
#include "utils.h"
#include "anderx/themes.h"
#include "anderx/wm.h"
#include "anderx/anderx.h"
#include "andgdi/andgdi.h"


#define MOUSE_DATA_PORT 0x60
#define MOUSE_STATUS_PORT 0x64

volatile int esc_pressed = 0;

// Global variables for getting info
static unsigned int mouse_cycle = 0;
static signed char mouse_byte[3];
int mouse_x = 0;
int mouse_y = 0;

static int old_mouse_x = 0;
static int old_mouse_y = 0;
static int cursor_drawn = 0;

int mouse_left  = 0;
int mouse_right = 0;
int mouse_mid   = 0;

int ui_hovered = 0; 

// Wait for controller to be ready
void mouse_wait(unsigned int type) {
    unsigned int timeout = 100000;
    if (type == 0) { // Input
        while (timeout--) {
            if ((inb(MOUSE_STATUS_PORT) & 1) == 1) return;
        }
    } else { // Output
        while (timeout--) {
            if ((inb(MOUSE_STATUS_PORT) & 2) == 0) return;
        }
    }
}

// Send command to mouse
void mouse_write(unsigned int write) {
    mouse_wait(1);
    outb(MOUSE_STATUS_PORT, 0xD4); // Write to mouse
    mouse_wait(1);
    outb(MOUSE_DATA_PORT, write);
}

// Read response from mouse
unsigned int mouse_read() {
    mouse_wait(0);
    return inb(MOUSE_DATA_PORT);
}

// Initialization
void mouse_init() {
    mouse_wait(1);
    outb(MOUSE_STATUS_PORT, 0xA8); // Enable auxiliary port
    
    mouse_wait(1);
    outb(MOUSE_STATUS_PORT, 0x20); // Read config byte
    mouse_wait(0);
    unsigned int status = inb(MOUSE_DATA_PORT) | 2; // Set bit 1 for IRQ 12
    
    mouse_wait(1);
    outb(MOUSE_STATUS_PORT, 0x60); // Write config byte
    mouse_wait(1);
    outb(MOUSE_DATA_PORT, status);
    
    mouse_write(0xF6); // Set defaults
    mouse_read();      // Acknowledge
    mouse_write(0xF4); // Enable reporting
    mouse_read();      // Acknowledge
}

// Interrupt Handler (IRQ 12)
void mouse_handler() {
    unsigned int status = inb(MOUSE_STATUS_PORT);
    while (status & 1) { // While data available
        if (!(status & 0x20)) { // It's keyboard data, leave it for the shell!
            break; 
        }

        unsigned int byte = inb(MOUSE_DATA_PORT);
        
        // Sync check
        if (mouse_cycle == 0 && !(byte & 0x08)) {
            status = inb(MOUSE_STATUS_PORT);
            continue; 
        }
        
        mouse_byte[mouse_cycle] = byte;
        mouse_cycle++;
        
        if (mouse_cycle == 3) {
            mouse_cycle = 0;
            mouse_left  = mouse_byte[0] & 0x01;
            mouse_right = mouse_byte[0] & 0x02;
            mouse_mid   = mouse_byte[0] & 0x04;

            mouse_x += mouse_byte[1];
            mouse_y -= mouse_byte[2];

            if (mouse_x < 0) {
                mouse_x = 0;
            }
            if (mouse_y < 0) {
                mouse_y = 0;
            }
            if (mouse_x > (int)fb_width() - 8) {
                mouse_x = fb_width() - 8;
            }
            if (mouse_y > (int)fb_height() - 8) {
                mouse_y = fb_height() - 8;
            }
        }
        status = inb(MOUSE_STATUS_PORT);
    }
}

// 0 = transparent, 1 = black (outline), 2 = white (fill)
unsigned char mouse_texture_default[8][8] = {
    {1, 1, 0, 0, 0, 0, 0, 0},
    {1, 2, 1, 0, 0, 0, 0, 0},
    {1, 2, 2, 1, 0, 0, 0, 0},
    {1, 2, 2, 2, 1, 0, 0, 0},
    {1, 2, 2, 2, 2, 1, 0, 0},
    {1, 2, 2, 2, 2, 1, 0, 0},
    {1, 2, 2, 1, 1, 0, 0, 0},
    {1, 1, 1, 0, 0, 0, 0, 0},
};

unsigned char mouse_texture_hover[8][8] = {
    {0, 0, 1, 1, 1, 0, 0, 0},
    {0, 0, 1, 2, 1, 0, 0, 0},
    {0, 0, 1, 2, 1, 0, 0, 0},
    {0, 1, 1, 2, 1, 1, 1, 1},
    {1, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 1},
    {0, 1, 2, 2, 2, 2, 2, 1},
    {0, 0, 1, 1, 1, 1, 1, 0},
};

unsigned char mouse_texture_press[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 0, 0, 0},
    {0, 0, 1, 2, 1, 0, 0, 0},
    {0, 1, 1, 2, 1, 1, 1, 1},
    {1, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 1},
    {0, 1, 2, 2, 2, 2, 2, 1},
    {0, 0, 1, 1, 1, 1, 1, 0},
};

void get_mouse_texture(int x, int y) {
    const Theme *t = active_theme;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            unsigned char idx;
            if (mouse_left)
                idx = mouse_texture_press[row][col];
            else if (ui_hovered)
                idx = mouse_texture_hover[row][col];
            else
                idx = mouse_texture_default[row][col];

            if (active_theme == &dark_theme || active_theme == &cool_teal) {
                if (idx == 1) idx = 2;
                else if (idx == 2) idx = 1;
            }

            if (idx == 0) continue;  // transparent

            // Map the palette numbers to 32-bit RGB
            unsigned int color = (idx == 1) ? 0x00000000 : 0x00FFFFFF; 
            draw_pixel(x + col, y + row, color);
        }
    }
}   
 
void render_mouse() {
    // Get mouse coords
    track_mouse();

    // Move mouse texture
    get_mouse_texture(mouse_x, mouse_y);
    
    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
}

void track_mouse() {
    mouse_handler();
}

