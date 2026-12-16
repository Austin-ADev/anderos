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

#include "utils.h"

int cursor_x = 0;  
int cursor_y = 0;

char keyboard_map[128] = {
    [0x1B] = '\e',  // Escape
    [0x0E] = '\b', // Backspace
    [0x1C] = '\n', // Enter
    [0x39] = ' ',  // Space
    [0x1E] = 'a',
    [0x30] = 'b', 
    [0x2E] = 'c', 
    [0x20] = 'd', 
    [0x12] = 'e',
    [0x21] = 'f', 
    [0x22] = 'g', 
    [0x23] = 'h', 
    [0x17] = 'i', 
    [0x24] = 'j',
    [0x25] = 'k', 
    [0x26] = 'l', 
    [0x32] = 'm', 
    [0x31] = 'n', 
    [0x18] = 'o',
    [0x19] = 'p', 
    [0x10] = 'q', 
    [0x13] = 'r', 
    [0x1F] = 's', 
    [0x14] = 't',
    [0x16] = 'u', 
    [0x2F] = 'v', 
    [0x11] = 'w', 
    [0x2D] = 'x', 
    [0x15] = 'y',
    [0x2C] = 'z'
};

#define KBD_BUF_SIZE 64
static char kbd_buffer[KBD_BUF_SIZE];
static int kbd_head = 0;
static int kbd_tail = 0;

// Call this once per frame to drain the hardware buffer
void keyboard_poll() {
    unsigned char status = inb(0x64);
    while (status & 1) {
        // Is it keyboard inputs?
        if (!(status & 0x20)) {
            unsigned char scancode = inb(0x60);
            if (scancode < 128) {
                int next = (kbd_head + 1) % KBD_BUF_SIZE;
                if (next != kbd_tail) {
                    kbd_buffer[kbd_head] = keyboard_map[scancode];
                    kbd_head = next;
                }
            }
        } else {
            // If its mouse data, break!
            break;
        }
        status = inb(0x64);
    }
}

// Widgets call this to get a key (non-blocking)
char poll_key() {
    if (kbd_head == kbd_tail) return 0; // Buffer empty
    char c = kbd_buffer[kbd_tail];
    kbd_tail = (kbd_tail + 1) % KBD_BUF_SIZE;
    return c;
}

unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "dN"(port));
    return result;
}

void outb(unsigned short port, unsigned char data) {
    __asm__ volatile ("outb %0, %1" : : "a"(data), "dN"(port));
}

unsigned char input(unsigned short port) {
    unsigned char ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "dN"(port));
    return ret;
}

void delay_1s() {
    volatile unsigned int i;
    for (i = 0; i < 100000000; i++) {}
}

void beep_1000hz() {
    outb(0x43, 0xB6);
    outb(0x42, 1193 & 0xFF);
    outb(0x42, (1193 >> 8) & 0xFF);
    outb(0x61, inb(0x61) | 3);   // start
    delay_1s();
    outb(0x61, inb(0x61) & 0xFC); // stop
}

// Utils

char get_key() {
    while (1) {
        unsigned char status = inb(0x64);
        
        // If data is available (bit 0) AND it's from the keyboard (bit 5 is 0)
        if ((status & 1) && !(status & 0x20)) {
            unsigned char scancode = inb(0x60);
            
            if (scancode >= 128) {
                return 0; // Ignore key releases
            }
            return keyboard_map[scancode];
        }
    }
}

void move_cursor() {
    unsigned short pos = (cursor_y * 80) + cursor_x;
    outb(0x3D4, 14);
    outb(0x3D5, pos >> 8);
    outb(0x3D4, 15);
    outb(0x3D5, pos & 0xFF);

}

int strcmp(char *s1, char *s2) {
    while (*s1 != '\0' && *s1 == *s2) {
        s1++;
        s2++;
    }

    if (*s1 == *s2) {
        return 0;
    } else {
        return 1;
    }
}

void scroll_screen() {
    volatile char *video = (volatile char*) 0xB8000;

    // Move every row up by one
    for (int i = 0; i < 80 * 24 * 2; i++) {
        video[i] = video[i + 160]; 
    }

    // Clear the last row
    for (int i = 80 * 24 * 2; i < 80 * 25 * 2; i += 2) {
        video[i] = ' ';
        video[i + 1] = 0x07;
    }

    // Keep cursor on the last row
    cursor_y = 24;
}

void print_char(char c) {
    volatile char *video = (volatile char*) 0xB8000;

    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else {
        int offset = (cursor_y * 80 + cursor_x) * 2;
        video[offset] = c;
        video[offset + 1] = 0x07;
        cursor_x++;

        if (cursor_x >= 80) {
            cursor_x = 0;
            cursor_y++;
        }
    }
    move_cursor();

    if (cursor_y >= 25) {
        scroll_screen();
    }
}

void *strcpy(char *dst, const char *src) {
    while ((*dst++ = *src++)) ;
    return dst - 1;
}   

void *memset(void *dst, int c, unsigned int len) {
    unsigned char *d = (unsigned char *)dst;
    while (len--)
        *d++ = (unsigned char)c;
    return dst;
}  

void clear_screen() {
    volatile char *video = (volatile char*) 0xB8000;

    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video[i] = ' ';
        video[i + 1] = 0x07;
    }
    cursor_x = 0;
    cursor_y = 0;

    move_cursor();
}

void print_string(const char *str) {
    while (*str != '\0') {
        print_char(*str);
        str++;
    }
}

void print_int(unsigned int n) {
    char buf[12];
    int i = 0;
    if (n == 0) { print_char('0'); return; }
    while (n > 0) {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }
    while (i > 0) {
        print_char(buf[--i]);
    }
}

void wait_for_keypress() {
    while (1) {
        char c = get_key();
        if (c != 0) {
            break; // It's a real key press, break the loop!
        }
    }
}

int point_in_rect(int px, int py, int x, int y, int w, int h) {
    return px >= x && px < x + w && py >= y && py < y + h;
}   

// Custom Commands:

void reboot() {
    outb(0x64, 0xFE); // Send reset command to keyboard controller
}

void uptime() {
    unsigned int *ticks = (unsigned int *)0x046C;
    print_string("Uptime Since Boot (18.2 tps): ");
    print_int(*ticks); // Now it reads all 32 bits!
    print_string(" ticks\n");
}

void serial_init() {
    outb(0x3F8 + 1, 0x00);    // Disable interrupts
    outb(0x3F8 + 3, 0x80);    // Enable DLAB (set baud rate divisor)
    outb(0x3F8 + 0, 0x03);    // Set divisor to 3 (38400 baud)
    outb(0x3F8 + 1, 0x00);    // High byte of divisor
    outb(0x3F8 + 3, 0x03);    // 8 bits, no parity, one stop bit (clears DLAB!)
    outb(0x3F8 + 2, 0xC7);    // Enable FIFO, clear them, 14-byte threshold
    outb(0x3F8 + 4, 0x0B);    // IRQs enabled, RTS/DSR set
}

void serial_write(const char *str) {
    while (*str) {
        while ((inb(0x3F8 + 5) & 0x20) == 0);  // Wait for TX ready
        outb(0x3F8, *str++);
    }
}

void serial_write_int(int n) {
    char buf[12];
    int i = 0;
    
    // Handle 0 and negative numbers
    if (n == 0) {
        serial_write("0");
        return;
    }
    if (n < 0) {
        serial_write("-");
        n = -n;
    }
    
    // Extract numbers
    while (n > 0) {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }
    
    // Reverse the digits as they get written backwards
    char out[12];
    int j = 0;
    while (i > 0) {
        out[j++] = buf[--i];
    }
    out[j] = '\0';
    
    serial_write(out);
}