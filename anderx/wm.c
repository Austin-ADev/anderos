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

#include "wm.h"
#include "anderx.h"
#include "themes.h"
#include "../andgdi/andgdi.h"
#include "../desktop/desktop.h"
#include "../icons.h"
#include "../mouse.h"
#include "../utils.h"

#define MAX_WINDOWS 20
static Window windows[MAX_WINDOWS];
static int window_count = 0;

void wm_init() {
    window_count = 0;
}

// Create a new window
Window* wm_create_window(int x, int y, int w, int h, const char *title, WindowDrawFunc draw_func) {

    // Check if wm is maxed out
    if (window_count >= MAX_WINDOWS) {
        return NULL;
    }

    // Increment the number of windows
    Window *win = &windows[window_count++];

    // Assign vars
    win->x = x;
    win->y = y;
    win->w = w;
    win->h = h;
    win->title = title;
    
    // Set state
    win->is_dragging = 0;

    // Assign draw function
    win->draw_func = draw_func;

    // Set up elements
    win->title_label = label_new(x + 5, y + 2, title);

    // Close button
    win->close_btn = icon_button_new(x + w - 16, y + 2, 12, 12, (void*)close_icon, NULL, NULL, 8, 8);
    win->close_btn.format = ICON_THEMED;

    return win;
}

// Call this every frame!
void wm_update_and_draw_all() {
    // Get current theme
    const Theme *t = active_theme;

    for (int i = 0; i < window_count; i++) {
        Window *win = &windows[i];

        // Check if hovered over important things
        int over_titlebar = point_in_rect(mouse_x, mouse_y, win->x, win->y, win->w, 16);
        int over_close_btn = point_in_rect(mouse_x, mouse_y, win->close_btn.x, win->close_btn.y, win->close_btn.w, win->close_btn.h);

        // Handle dragging by moving window coords
        if (over_titlebar && !over_close_btn && mouse_left && !win->is_dragging) {
            win->is_dragging = 1;

            // Change coords by dx and dy
            win->drag_offset_x = mouse_x - win->x;
            win->drag_offset_y = mouse_y - win->y;
        }

        if (!mouse_left) {
            win->is_dragging = 0;
        }

        // Handle dragging by moving elements
        if (win->is_dragging) {
            // Get NEW window coords
            win->x = mouse_x - win->drag_offset_x;
            win->y = mouse_y - win->drag_offset_y;

            // limits
            if (win->x < -win->w + 20) {
                win->x = -win->w + 20;
            }
            if (win->y < 0) {
                win->y = 0;
            }
            
            // Keep ui elements in the same place on the window
            win->title_label.x = win->x + 5;
            win->title_label.y = win->y + 2;
            win->close_btn.x = win->x + win->w - 16;
            win->close_btn.y = win->y + 2;
        }

        // Draw the window:

        // Draw the window body 
        draw_rectangle(win->x, win->y, win->w, win->h, true, t->borderColor, t->fillColor);
        // Draw the titlebar and label
        draw_rectangle(win->x, win->y, win->w, 16, true, COL_BLACK, COL_BLUE);
        draw_label(&win->title_label);
        // Draw close button
        draw_icon_button(&win->close_btn);

        // Call the window's draw function (how you add elements to the body)
        if (win->draw_func) {
            win->draw_func(win);
        }
    }
}