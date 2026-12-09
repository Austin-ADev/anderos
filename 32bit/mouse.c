#include "mouse.h"
#include "utils.h"
#include "anderx/themes.h"


#define MOUSE_DATA_PORT 0x60
#define MOUSE_STATUS_PORT 0x64


volatile int esc_pressed = 0;

// Global variables for packet accumulation
static unsigned char mouse_cycle = 0;
static signed char mouse_byte[3];
int mouse_x = 0;
int mouse_y = 0;

static unsigned char save_buffer[8][8];
static int old_mouse_x = 0;
static int old_mouse_y = 0;
static int cursor_drawn = 0;

int mouse_left  = 0;
int mouse_right = 0;
int mouse_mid   = 0;

int ui_hovered = 0; 

// Wait for controller to be ready
void mouse_wait(unsigned char type) {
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
void mouse_write(unsigned char write) {
    mouse_wait(1);
    outb(MOUSE_STATUS_PORT, 0xD4); // Write to mouse
    mouse_wait(1);
    outb(MOUSE_DATA_PORT, write);
}

// Read response from mouse
unsigned char mouse_read() {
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
    unsigned char status = inb(MOUSE_DATA_PORT) | 2; // Set bit 1 for IRQ 12
    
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
    unsigned char status = inb(MOUSE_STATUS_PORT);
    while (status & 1) { // While data available
        if (!(status & 0x20)) { // It's keyboard data, leave it for the shell!
            break; 
        }

        unsigned char byte = inb(MOUSE_DATA_PORT);
        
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
            
            if (mouse_x < 0) mouse_x = 0;
            if (mouse_x > 312) mouse_x = 312;
            if (mouse_y < 0) mouse_y = 0;
            if (mouse_y > 192) mouse_y = 192;
        }
        status = inb(MOUSE_STATUS_PORT);
    }
}

// 2 = transparent, 0 = black (outline), 15 = white (fill)
unsigned char mouse_texture_default[8][8] = {
    {0, 0, 2, 2, 2, 2, 2, 2},
    {0, 15, 0, 2, 2, 2, 2, 2},
    {0, 15, 15, 0, 2, 2, 2, 2},
    {0, 15, 15, 15, 0, 2, 2, 2},
    {0, 15, 15, 15, 15, 0, 2, 2},
    {0, 15, 15, 15, 15, 0, 2, 2},
    {0, 15, 15, 0, 0, 2, 2, 2},
    {0, 0, 0, 2, 2, 2, 2, 2},
};

unsigned char mouse_texture_hover[8][8] = {
    {2, 2, 0, 0, 0, 2, 2, 2},
    {2, 2, 0, 15, 0, 2, 2, 2},
    {2, 2, 0, 15, 0, 2, 2, 2},
    {2, 0, 0, 15, 0, 0, 0, 0},
    {0, 15, 0, 15, 15, 15, 15, 0},
    {0, 15, 15, 15, 15, 15, 15, 0},
    {2, 0, 15, 15, 15, 15, 15, 0},
    {2, 2, 0, 0, 0, 0, 0, 2},
};

unsigned char mouse_texture_press[8][8] = {
    {2, 2, 2, 2, 2, 2, 2, 2},
    {2, 2, 0, 0, 0, 2, 2, 2},
    {2, 2, 0, 15, 0, 2, 2, 2},
    {2, 0, 0, 15, 0, 0, 0, 0},
    {0, 15, 0, 15, 15, 15, 15, 0},
    {0, 15, 15, 15, 15, 15, 15, 0},
    {2, 0, 15, 15, 15, 15, 15, 0},
    {2, 2, 0, 0, 0, 0, 0, 2},
};

void get_mouse_texture(int x, int y) {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;
    
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            unsigned char color;
            
            // Priority: Click > Hover > Normal
            if (mouse_left) {
                color = mouse_texture_press[row][col];
            } else if (ui_hovered) {
                color = mouse_texture_hover[row][col];
            } else {
                color = mouse_texture_default[row][col];
            }

            if (active_theme == &theme_dark) {
                if (color == 0) color = 15;
                else if (color == 15) color = 0;
            }
            
            if (color != 2) { // 2 is transparent
                int screen_x = x + col;
                int screen_y = y + row;
                if (screen_x >= 0 && screen_x < 320 && screen_y >= 0 && screen_y < 200) {
                    vga[(screen_y * 320) + screen_x] = color;
                }
            }
        }
    }
}

void render_mouse() {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;
    track_mouse(); // Get new x and y
    

    // This keeps the mouse from redrawing.
    // if (mouse_x == old_mouse_x && mouse_y == old_mouse_y && cursor_drawn) {
    //     return; 
    // }

    // Restore the old background
    if (cursor_drawn) {
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                if (old_mouse_x + col >= 0 && old_mouse_x + col < 320 &&
                    old_mouse_y + row >= 0 && old_mouse_y + row < 200) {
                    vga[((old_mouse_y + row) * 320) + (old_mouse_x + col)] = save_buffer[row][col];
                }
            }
        }
    }
    
    // Save the new background
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (mouse_x + col >= 0 && mouse_x + col < 320 &&
                mouse_y + row >= 0 && mouse_y + row < 200) {
                save_buffer[row][col] = vga[((mouse_y + row) * 320) + (mouse_x + col)];
            }
        }
    }
    
    // Draw the mouse
    get_mouse_texture(mouse_x, mouse_y);
    
    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
    cursor_drawn = 1;

    
}

void track_mouse() {
    mouse_handler();
}

