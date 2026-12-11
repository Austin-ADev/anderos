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

#include "apps.h"
#include "../../anderx/anderx.h"
#include "../../andgdi/andgdi.h"

void demo_window_draw(Window *win) {
    static Button btn;
    static TextBox textbox;
    static int initialized = 0;

    if (!initialized) {
        btn = button_new(0, 0, 80, 20, "Click Me");
        textbox = textbox_new(0, 0, 150, 20, "Type here...");
        initialized = 1;
    }

    btn.x = win->x + 10;
    btn.y = win->y + 25;
    
    textbox.x = win->x + 10;
    textbox.y = win->y + 55;

    // Draw elements
    draw_button(&btn);
    draw_textbox(&textbox);
    

    if (btn.was_clicked) {
        // Do something!
    }
}