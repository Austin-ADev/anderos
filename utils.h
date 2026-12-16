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

#ifndef UTILS_H
#define UTILS_H

// Global cursor variables (defined in utils.c)
extern int cursor_x;
extern int cursor_y;

// Hardware Port I/O
unsigned char inb(unsigned short port);
void outb(unsigned short port, unsigned char data);
unsigned char input(unsigned short port);
void delay_1s();
void beep_1000hz();

// Utils & Shell Helpers
char get_key();
void move_cursor();
int strcmp(char *s1, char *s2);
void scroll_screen();
void print_char(char c);
void keyboard_poll();
char poll_key();
void *memset(void *dst, int c, unsigned int len);
void *strcpy(char *dst, const char *src);

void clear_screen();
void print_string(const char *str);
void print_int(unsigned int n);
void wait_for_keypress();
int point_in_rect(int px, int py, int x, int y, int w, int h);

// Custom Commands
void reboot();
void uptime();

void serial_init();
void serial_write(const char *str);
void serial_write_int(int n);

#endif