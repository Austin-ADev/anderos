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
#include "../../anderx/wm.h" // Needed for MAX_WINDOWS
#include "../../kernel/pm/pm.h"

// A struct for the app's elements
typedef struct {
    Button btn;
    TextBox textbox;
} DemoState;

// Create one state for every possible window
static DemoState states[MAX_WINDOWS]; 
static int initialized[MAX_WINDOWS] = {0}; // Keeps track of which ones are set up

void demo_window_draw(Window *win) {
    // Get the state for THIS window using its ID
    DemoState *state = &states[win->id];

    // If this is the first time drawing this window, set it up!
    if (!initialized[win->id]) {
        state->btn = button_new(0, 0, 80, 20, "Click Me");
        state->textbox = textbox_new(0, 0, 150, 20, "Type here...");
        initialized[win->id] = 1;
    }

    // Update positions relative to the window
    state->btn.x = win->x + 10;
    state->btn.y = win->y + 25;
    
    state->textbox.x = win->x + 10;
    state->textbox.y = win->y + 55;

    // Draw elements
    draw_button(&state->btn);
    draw_textbox(&state->textbox);
    
    if (state->btn.was_clicked) {
        // Do something!
    }
}

void demo_main(void) {
    wm_create_window(100, 100, 250, 150, "Demo Window", demo_window_draw);
    for (;;) {
        pm_yield();
    }
}

void demo_main2(void) {
    wm_create_window(200, 200, 250, 150, "Demo Window 2", demo_window_draw);
    for (;;) {
        pm_yield();
    }
}

void demo_main3(void) {
    wm_create_window(300, 300, 250, 150, "Demo Window 3", demo_window_draw);
    for (;;) {
        pm_yield();
    }
}