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

#include "desktop.h"
#include "apps/apps.h"
#include "../andgdi/andgdi.h"
#include "../anderx/anderx.h"
#include "../anderx/themes.h"
#include "../anderx/wm.h"
#include "../icons.h"
#include "../mouse.h"
#include "../utils.h"

void init_desktop(Framebuffer fb) {
    init_gui(fb);
    mouse_init();

    wm_init();
    
    // Demo window test
    wm_create_window(100, 100, 250, 150, "Demo window", demo_window_draw);
    wm_create_window(500, 500, 500, 200, "Demo window 2", demo_window_draw);
    wm_create_window(200, 500, 100, 100, "Demo window 3", demo_window_draw);

    // Last
    draw_desktop();
}


void draw_desktop() {
    int theme_index = 0;
    active_theme = &dark_theme;

    // Create UI elements ONCE outside the loop
    
    // Start Button
    Button start_button = button_new(5, 0, 60, 20, "Start");
    
    // Start Button options
    Button menu_app1 = button_new(0, 0, 100, 25, "Terminal");
    Button menu_app2 = button_new(0, 0, 100, 25, "Settings");
    Button menu_app3 = button_new(0, 0, 100, 25, "Toggle Theme");

    // Icon test stuff
    IconButton old_icon = icon_button_new(10, 20, 20, 20, (unsigned int*)clock_icon, (unsigned int*)info_icon, (unsigned int*)restore_icon, 8, 8);
    old_icon.format = ICON_THEMED;
    
    IconButton new_icon = icon_button_new(50, 20, 22, 30, (void*)aviation_f117_cursor, NULL, NULL, 18, 26);
    new_icon.format = ICON_COLOR; 

    IconButton new_icon_big = icon_button_new(100, 20, 40, 56, (void*)aviation_f117_cursor_big, NULL, NULL, 34, 50);
    new_icon.format = ICON_COLOR; 


    int start_menu_open = 0;
    esc_pressed = 0;

    // Rendering loop
    for (;;) {
        ui_hovered = 0; 
        keyboard_poll();
        track_mouse();

        // Theme stuff
        const Theme *t = active_theme;
        int tb_height = t->taskbar_thickness;
        
        // Screen specs
        int screen_h = fb_height();
        int screen_w = fb_width();

        // BG
        draw_rectangle(0, 0, screen_w, screen_h, true, t->desktop_bg_border_color, t->desktop_bg_color);
        draw_string("AnderOS Desktop", 10, 10, t->desktop_text_color);

        // Taskbar
        draw_rectangle(0, screen_h - tb_height, screen_w, tb_height, true, t->taskbar_border, t->taskbar_color);
        
        // Start button stuff
        start_button.y = screen_h - tb_height + 2;
        start_button.h = tb_height - 4;
        draw_button(&start_button);

        if (start_button.was_clicked) {
            start_menu_open = !start_menu_open;
        }

        if (start_menu_open) {
            int menu_x = 5;
            int menu_y = screen_h - tb_height - 85; 
            int menu_w = 100;
            int menu_h = 85;

            draw_rectangle(menu_x, menu_y, menu_w, menu_h, true, t->menu_border, t->menu_color); 

            menu_app1.x = menu_x + 2; menu_app1.y = menu_y + 2;
            menu_app2.x = menu_x + 2; menu_app2.y = menu_y + 30;
            menu_app3.x = menu_x + 2; menu_app3.y = menu_y + 58;

            draw_button(&menu_app1);
            draw_button(&menu_app2);
            draw_button(&menu_app3);

            // if "app" is clicked
            if (menu_app3.was_clicked) {
                theme_index = !theme_index;
                active_theme = (theme_index == 0) ? &dark_theme : &cool_teal;
                start_menu_open = 0; 
            }
            if (menu_app1.was_clicked || menu_app2.was_clicked) {
                start_menu_open = 0; 
            }

            // Click-Away Logic
            if (mouse_left && !point_in_rect(mouse_x, mouse_y, menu_x, menu_y, menu_w, menu_h) 
                && !point_in_rect(mouse_x, mouse_y, start_button.x, start_button.y, start_button.w, start_button.h)) {
                static int last_mouse = 0;
                if (!last_mouse) { 
                    start_menu_open = 0;
                }
                last_mouse = mouse_left;
            }
        }
        // End of start button code

        draw_icon_button(&old_icon);
        draw_icon_button(&new_icon);
        draw_icon_button(&new_icon_big);
        wm_update_and_draw_all();

        render_mouse();
        swap_buffers();
    }
}

void exit_desktop() {
    clear_graphics();
}