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
#include "../kernel/pm/pm.h"
#include "anderx.h"
#include "themes.h"
#include "../andgdi/andgdi.h"
#include "../icons.h"
#include "../mouse.h"
#include "../utils.h"

static Window windows[MAX_WINDOWS];
static int window_count = 0;

static int pending_destroy = -1;

// Start window manager
void wm_init() {
    window_count = 0;
}

void wm_focus_window(int index) {
    // Check if window is already on top
    if (index == window_count - 1) {
        return;
    }

    // Save the window that we want to be on top
    Window temp = windows[index];

    // Shift all window's values back by one
    for (int i = index; i < window_count -1; i++) {
        windows[i] = windows [i + 1];
    }

    // Bring it forward
    windows[window_count - 1] = temp;
}

// Create a new window
Window* wm_create_window(int x, int y, int w, int h, const char *title, WindowDrawFunc draw_func) {

    // Check if wm is maxed out
    if (window_count >= MAX_WINDOWS) {
        return NULL;
    }

    // Increment the number of windows
    Window *win = &windows[window_count++];

    // Assign an id
    win->id = window_count - 1;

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

    win->was_left_down = 0;
    win->user_data = NULL;

    // set process id:
    win->owner_pid = pm_current_pid();

    return win;
}

static void wm_destroy_window(int index) {
    for (int i = index; i < window_count - 1; i++) {
        windows[i] = windows[i + 1];
    }
    window_count--;
}

// Call this every frame!
void wm_update_and_draw_all() {
    const Theme *t = active_theme;

    // Check which window is active
    for (int i = window_count - 1; i >= 0; i--) {
        Window *win = &windows[i];

        // Check if mouse is over window body or titlebar or close button
        int over_titlebar = point_in_rect(mouse_x, mouse_y, win->x, win->y, win->w, 16);
        int over_close_btn = point_in_rect(mouse_x, mouse_y, win->close_btn.x, win->close_btn.y, win->close_btn.w, win->close_btn.h);
        int over_window_body = point_in_rect(mouse_x, mouse_y, win->x, win->y, win->w, win->h);

        // See if part of the window was clicked.
        if (over_window_body && mouse_left && !win->was_left_down || over_titlebar && mouse_left && !win->was_left_down || over_close_btn && mouse_left && !win->was_left_down) {
            wm_focus_window(i);
            break;
        }
    }

    // Handle dragging
    for (int i = 0; i < window_count; i++) {
        Window *win = &windows[i];

        int over_titlebar = point_in_rect(mouse_x, mouse_y, win->x, win->y, win->w, 16);
        int over_close_btn = point_in_rect(mouse_x, mouse_y, win->close_btn.x, win->close_btn.y, win->close_btn.w, win->close_btn.h);

        // Handle dragging by moving window coords
        if (over_titlebar && !over_close_btn && mouse_left && !win->is_dragging) {
            // Change dragging state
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

            // keep titlebar on screen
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
        
        // Save the mouse state
        win->was_left_down = mouse_left;
    }

    // Draw stuff (back to front)
    for (int i = 0; i < window_count; i++) {
        Window *win = &windows[i];

        // Draw the window body 
        draw_rectangle(win->x, win->y, win->w, win->h, true, t->window_border_color, t->window_body_color);

        // Make the active window's titlebar color blue and unactive grey
        unsigned int title_color = (i == window_count - 1) ? t->titlebar_color_focus : t->titlebar_color;

        // Draw the titlebar and label
        draw_rectangle(win->x, win->y, win->w, 16, true, t->titlebar_border_color, title_color);
        draw_label(&win->title_label);
        
        // Draw close button
        draw_icon_button(&win->close_btn);

        if (win->close_btn.was_clicked) {
            pending_destroy = i;
        }

        // Call the app's draw function
        if (win->draw_func) {
            win->draw_func(win);
        
        }
    }

    if (pending_destroy >= 0) {
        pm_kill(windows[pending_destroy].owner_pid);
        wm_destroy_window(pending_destroy);
        pending_destroy = -1;
    }
}