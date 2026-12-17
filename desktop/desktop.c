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
#include "../kernel/kernel.h"
#include "../kernel/pm/pm.h"
#include "apps/apps.h"
#include "../andgdi/andgdi.h"
#include "../anderx/anderx.h"
#include "../anderx/themes.h"
#include "../anderx/wm.h"
#include "../icons.h"
#include "../mouse.h"
#include "../utils.h"

typedef struct {
    int theme_index;
    int start_menu_open;
    int last_mouse;
    Button start_button;
    Button menu_terminal;
    Button menu_settings;
    Button menu_theme;
} Desktop;

static Desktop desktop;

static void desktop_init(void) {
    desktop.theme_index = 0;
    desktop.start_menu_open = 0;
    desktop.last_mouse = 0;

    desktop.start_button  = button_new(5, 0, 60, 20, "Start");
    desktop.menu_terminal = button_new(0, 0, 100, 25, "Terminal");
    desktop.menu_settings = button_new(0, 0, 100, 25, "Settings");
    desktop.menu_theme    = button_new(0, 0, 100, 25, "Toggle Theme");
}

static void desktop_draw_background(void) {
    const Theme *t = active_theme;

    draw_rectangle(0, 0, fb_width(), fb_height(), true, t->desktop_bg_border_color, t->desktop_bg_color);
    draw_string("AnderOS Desktop", 10, 10, t->desktop_text_color);
}

static void desktop_draw_taskbar(void) {
    const Theme *t = active_theme;
    int tb_height = t->taskbar_thickness;
    int screen_h = fb_height();
    int screen_w = fb_width();

    draw_rectangle(0, screen_h - tb_height, screen_w, tb_height, true, t->taskbar_border, t->taskbar_color);

    desktop.start_button.y = screen_h - tb_height + 2;
    desktop.start_button.h = tb_height - 4;
    draw_button(&desktop.start_button);

    if (desktop.start_button.was_clicked) {
        desktop.start_menu_open = !desktop.start_menu_open;
    }
}

static void desktop_draw_start_menu(void) {
    if (!desktop.start_menu_open) {
        return;
    }

    const Theme *t = active_theme;
    int tb_height = t->taskbar_thickness;
    int screen_h = fb_height();

    int menu_x = 5;
    int menu_y = screen_h - tb_height - 85;
    int menu_w = 100;
    int menu_h = 85;

    draw_rectangle(menu_x, menu_y, menu_w, menu_h, true, t->menu_border, t->menu_color);

    desktop.menu_terminal.x = menu_x + 2; desktop.menu_terminal.y = menu_y + 2;
    desktop.menu_settings.x = menu_x + 2; desktop.menu_settings.y = menu_y + 30;
    desktop.menu_theme.x    = menu_x + 2; desktop.menu_theme.y    = menu_y + 58;

    draw_button(&desktop.menu_terminal);
    draw_button(&desktop.menu_settings);
    draw_button(&desktop.menu_theme);

    if (desktop.menu_theme.was_clicked) {
        desktop.theme_index = !desktop.theme_index;
        active_theme = (desktop.theme_index == 0) ? &dark_theme : &cool_teal;
        desktop.start_menu_open = 0;
    }

    // Start button functionality:
    if (desktop.menu_terminal.was_clicked) {
        pm_spawn(demo_main);
        desktop.start_menu_open = 0;
    }
    if (desktop.menu_settings.was_clicked) {
        pm_spawn(demo_main2);
        desktop.start_menu_open = 0;
    }



    // Click-away (with the fixed last_mouse tracking)
    if (mouse_left
        && !point_in_rect(mouse_x, mouse_y, menu_x, menu_y, menu_w, menu_h)
        && !point_in_rect(mouse_x, mouse_y,desktop.start_button.x, desktop.start_button.y, desktop.start_button.w, desktop.start_button.h)) {
        if (!desktop.last_mouse) {
            desktop.start_menu_open = 0;
        }
    }
    desktop.last_mouse = mouse_left;
}

void desktop_main(void) {
    desktop_init();

    active_theme = &cool_teal;

    for (;;) {
        ui_hovered = 0;
        keyboard_poll();
        track_mouse();

        desktop_draw_background();
        desktop_draw_taskbar();
        desktop_draw_start_menu();
        wm_update_and_draw_all();

        render_mouse();
        swap_buffers();
        pm_yield();
    }
}

void exit_desktop() {
    clear_graphics();
}