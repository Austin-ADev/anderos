#include "andgdi.h"
#include "font.h"


void set_mode_13h() {
    outb(0x3C2, 0x63);
    outb(0x3C4, 0x00); outb(0x3C5, 0x03);
    outb(0x3C4, 0x01); outb(0x3C5, 0x01);
    outb(0x3C4, 0x02); outb(0x3C5, 0x0F);
    outb(0x3C4, 0x03); outb(0x3C5, 0x00);
    outb(0x3C4, 0x04); outb(0x3C5, 0x0E);
    
    outb(0x3D4, 0x11); outb(0x3D5, 0x0C); // Unlock CRTC
    outb(0x3D4, 0x00); outb(0x3D5, 0x5F);
    outb(0x3D4, 0x01); outb(0x3D5, 0x4F);
    outb(0x3D4, 0x02); outb(0x3D5, 0x50);
    outb(0x3D4, 0x03); outb(0x3D5, 0x82);
    outb(0x3D4, 0x04); outb(0x3D5, 0x54);
    outb(0x3D4, 0x05); outb(0x3D5, 0x80);
    outb(0x3D4, 0x06); outb(0x3D5, 0xBF);
    outb(0x3D4, 0x07); outb(0x3D5, 0x1F);
    outb(0x3D4, 0x08); outb(0x3D5, 0x00);
    outb(0x3D4, 0x09); outb(0x3D5, 0x41);
    outb(0x3D4, 0x0A); outb(0x3D5, 0x9C);
    outb(0x3D4, 0x0B); outb(0x3D5, 0x8E);
    outb(0x3D4, 0x0C); outb(0x3D5, 0x00); // Start address high
    outb(0x3D4, 0x0D); outb(0x3D5, 0x00); // Start address low
    outb(0x3D4, 0x0E); outb(0x3D5, 0x40);
    outb(0x3D4, 0x0F); outb(0x3D5, 0x96);
    outb(0x3D4, 0x10); outb(0x3D5, 0x00);
    outb(0x3D4, 0x11); outb(0x3D5, 0x8C);
    outb(0x3D4, 0x12); outb(0x3D5, 0xDF);
    outb(0x3D4, 0x13); outb(0x3D5, 0x28);
    outb(0x3D4, 0x14); outb(0x3D5, 0x00);
    outb(0x3D4, 0x15); outb(0x3D5, 0xE7);
    outb(0x3D4, 0x16); outb(0x3D5, 0x04);
    outb(0x3D4, 0x17); outb(0x3D5, 0xC3);
    outb(0x3D4, 0x18); outb(0x3D5, 0xFF);

    inb(0x3DA);

    for(int i = 0; i < 16; i++) { outb(0x3C0, i); outb(0x3C0, i); }
    outb(0x3C0, 0x20); 
    outb(0x3CE, 0x05); outb(0x3CF, 0x40); 
    outb(0x3CE, 0x06); outb(0x3CF, 0x05);  

    // Color Index

    outb(0x3C8, 0);  // Black
    outb(0x3C9, 0);  // 0 red
    outb(0x3C9, 0);  // 0 green
    outb(0x3C9, 0);  // 0 blue

    outb(0x3C8, 1);  // Blue
    outb(0x3C9, 0); // No red
    outb(0x3C9, 0);  // No green
    outb(0x3C9, 63);  // Max blue

    outb(0x3C8, 2);  // Green
    outb(0x3C9, 0); // No red
    outb(0x3C9, 42);  // Max green
    outb(0x3C9, 0);  // No blue

    outb(0x3C8, 3);   // Cyan
    outb(0x3C9, 0);   // No red
    outb(0x3C9, 63);  // Max green
    outb(0x3C9, 63);  // Max blue   

    outb(0x3C8, 4);  // Red
    outb(0x3C9, 63); // Max red
    outb(0x3C9, 0);  // No green
    outb(0x3C9, 0);  // No blue

    outb(0x3C8, 5);  // Purple
    outb(0x3C9, 63); // Max red
    outb(0x3C9, 0);  // No green
    outb(0x3C9, 63);  // Max blue

    outb(0x3C8, 6);  // Brown
    outb(0x3C9, 42); // Max red
    outb(0x3C9, 21);  // Max green
    outb(0x3C9, 0);  // No blue

    outb(0x3C8, 7);   // Light Gray
    outb(0x3C9, 42);  // Max red
    outb(0x3C9, 42);  // Max green
    outb(0x3C9, 42);  // Max blue

    outb(0x3C8, 8);   // Gray
    outb(0x3C9, 31);  // Half red
    outb(0x3C9, 31);  // Half green
    outb(0x3C9, 31);  // Half blue
    
    outb(0x3C8, 9);   // Light Blue
    outb(0x3C9, 31);  // Half red
    outb(0x3C9, 31);  // Half green
    outb(0x3C9, 63);  // Max blue
    
    outb(0x3C8, 10);  // Light Green
    outb(0x3C9, 21);  // Half red
    outb(0x3C9, 63);  // Max green
    outb(0x3C9, 21);  // Half blue
    
    outb(0x3C8, 11);  // Light Cyan
    outb(0x3C9, 31);  // Half red
    outb(0x3C9, 63);  // Max green
    outb(0x3C9, 63);  // Max blue
    
    outb(0x3C8, 12);  // Light Red
    outb(0x3C9, 63);  // Max red
    outb(0x3C9, 31);  // Half green
    outb(0x3C9, 31);  // Half blue
    
    outb(0x3C8, 13);  // Light Magenta
    outb(0x3C9, 63);  // Max red
    outb(0x3C9, 31);  // Half green
    outb(0x3C9, 63);  // Max blue
    
    outb(0x3C8, 14);  // Yellow
    outb(0x3C9, 63);  // Max red
    outb(0x3C9, 63);  // Max green
    outb(0x3C9, 0);  // No blue

    outb(0x3C8, 15);  // White
    outb(0x3C9, 63); // Max red
    outb(0x3C9, 63);  // Max green
    outb(0x3C9, 63);  // Max blue

    outb(0x3C8, 19);  // Darker Gray
    outb(0x3C9, 13); // not much red
    outb(0x3C9, 13);  // not much green
    outb(0x3C9, 13);  // not much blue
}

void set_mode_03h() {
    // Switch back to standard text mode (for your shell)
    outb(0x3C2, 0x67);
    outb(0x3C4, 0x00); outb(0x3C5, 0x03);
    outb(0x3C4, 0x01); outb(0x3C5, 0x00);
    outb(0x3C4, 0x02); outb(0x3C5, 0x03);
    outb(0x3C4, 0x03); outb(0x3C5, 0x00);
    outb(0x3C4, 0x04); outb(0x3C5, 0x02);
    
    outb(0x3D4, 0x11); outb(0x3D5, 0x0C);
    outb(0x3D4, 0x00); outb(0x3D5, 0x5F);
    outb(0x3D4, 0x01); outb(0x3D5, 0x4F);
    outb(0x3D4, 0x02); outb(0x3D5, 0x50);
    outb(0x3D4, 0x03); outb(0x3D5, 0x82);
    outb(0x3D4, 0x04); outb(0x3D5, 0x55);
    outb(0x3D4, 0x05); outb(0x3D5, 0x81);
    outb(0x3D4, 0x06); outb(0x3D5, 0xBF);
    outb(0x3D4, 0x07); outb(0x3D5, 0x1F);
    outb(0x3D4, 0x08); outb(0x3D5, 0x00);
    outb(0x3D4, 0x09); outb(0x3D5, 0x0F);
    outb(0x3D4, 0x0A); outb(0x3D5, 0x0D);
    outb(0x3D4, 0x0B); outb(0x3D5, 0x0E);
    outb(0x3D4, 0x0C); outb(0x3D5, 0x00);
    outb(0x3D4, 0x0D); outb(0x3D5, 0x00);
    outb(0x3D4, 0x0E); outb(0x3D5, 0x00);
    outb(0x3D4, 0x0F); outb(0x3D5, 0x00);
    outb(0x3D4, 0x10); outb(0x3D5, 0x9C);
    outb(0x3D4, 0x11); outb(0x3D5, 0x8E);
    outb(0x3D4, 0x12); outb(0x3D5, 0x8F);
    outb(0x3D4, 0x13); outb(0x3D5, 0x28);
    outb(0x3D4, 0x14); outb(0x3D5, 0x1F);
    outb(0x3D4, 0x15); outb(0x3D5, 0x96);
    outb(0x3D4, 0x16); outb(0x3D5, 0xB9);
    outb(0x3D4, 0x17); outb(0x3D5, 0xA3);
    outb(0x3D4, 0x18); outb(0x3D5, 0xFF);

    
    // 1. Reset VGA flip-flop and tell it to look at text memory (0xB8000)
    inb(0x3DA); 
    outb(0x3CE, 0x05); outb(0x3CF, 0x10); 
    outb(0x3CE, 0x06); outb(0x3CF, 0x0E); 

    // 2. Reset the palette to standard text mode colors
    outb(0x3C8, 0); 
    for (int i = 0; i < 16; i++) {
        outb(0x3C9, (i & 4) ? 42 : 0); 
        outb(0x3C9, (i & 2) ? 42 : 0); 
        outb(0x3C9, (i & 1) ? 42 : 0); 
    }

    // 3. Enable video
    outb(0x3C0, 0x20);
}


void init_gui() {
    set_mode_13h();
    clear_graphics();
}

void exit_gui() {
    set_mode_03h();

}

// Utils

// Print out character
void draw_char(char c, int x, int y, unsigned char color) {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;

    for (int row = 0; row < 8; row++) {
        unsigned char row_data = font8x8_basic[(int)c][row];

        for (int col = 0; col < 8; col++) {
            if ((row_data >> (7 - col)) & 1) {
                vga[((y + row) * 320) + (x + col)] = color;
            }
        }
    }
}
// Print out string of characters

void draw_string(const char *str, int start_x, int y, unsigned char color) {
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

void draw_blinker(int x, int y, unsigned char color) {
    draw_rectangle(x, y, 8, 2, true, color, color);
}


void clear_graphics() {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;
    for (int i = 0; i < 65536; i++) {
        vga[i] = 0; // Fill the ENTIRE 64KB with black
    }
} 

void draw_rectangle(int x, int y, int w, int h, _Bool isFilled, unsigned char borderColor, unsigned char fillColor) {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;
    
    for (int current_y = y; current_y < y + h; current_y++) {
        for (int current_x = x; current_x < x + w; current_x++) {
            
            if (current_x >= 0 && current_x < 320 && current_y >= 0 && current_y < 200) {
                int is_border = (current_y == y || current_y == y + h - 1 || current_x == x || current_x == x + w - 1);
                
                if (is_border) {
                    vga[(current_y * 320) + current_x] = borderColor;
                } else if (isFilled) {
                    vga[(current_y * 320) + current_x] = fillColor;
                }
            }
        }
    }
}

void draw_circle(int x, int y, int r, _Bool isFilled, unsigned char borderColor, unsigned char fillColor) {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;

    // (x - cx)^2 + (y - cy)^2 <= r^2
    for (int current_y = y - r; current_y <= y + r; current_y++) {
        for (int current_x = x - r; current_x <= x + r; current_x++) {
            
            int dist_sq = (current_x - x) * (current_x - x) + (current_y - y) * (current_y - y);
            
            if (current_x >= 0 && current_x < 320 && current_y >= 0 && current_y < 200) {
                
                if (dist_sq <= r * r && dist_sq >= (r - 1) * (r - 1)) {
                    vga[(current_y * 320) + current_x] = borderColor;
                } else if (isFilled && dist_sq <= (r - 1) * (r - 1)) {
                    vga[(current_y * 320) + current_x] = fillColor;
                }
                
            }
        }
    }
}