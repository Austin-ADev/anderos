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

#ifndef WM_H
#define WM_H

#include "anderx.h"

typedef struct Window Window; 
typedef void (*WindowDrawFunc)(Window *win);

#define MAX_WINDOWS 100

struct Window {
    // Identification to make elements unique
    int id;

    // Self explanatory, ok?
    int x, y, w, h;
    const char *title;
    
    // Dragging state
    int is_dragging;
    int drag_offset_x;
    int drag_offset_y;
    int was_left_down; 
    
    // Window ui elements that the WM controls
    IconButton close_btn;
    Label title_label;
    
    // The window's draw func
    WindowDrawFunc draw_func; 

    void *user_data;

    // Process id (pid)
    int owner_pid;
};

// Start window manager
void wm_init();

// Window logic
void wm_focus_window(int index);
Window* wm_create_window(int x, int y, int w, int h, const char *title, WindowDrawFunc draw_func);

// Call every frame to keep the window working
void wm_update_and_draw_all();

#endif