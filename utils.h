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

#endif