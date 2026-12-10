#ifndef MOUSE_H
#define MOUSE_H

extern unsigned char mouse_texture_default[8][8];
extern unsigned char mouse_texture_hover[8][8];
extern unsigned char mouse_texture_press[8][8];

extern volatile int esc_pressed;

extern int mouse_x, mouse_y;
extern int mouse_left, mouse_right, mouse_mid;
extern int ui_hovered;

void get_mouse_texture(int x, int y);
void render_mouse(void);
void track_mouse(void);
void mouse_init(void);

#endif