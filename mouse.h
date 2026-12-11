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