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

#ifndef THEMES_H
#define THEMES_H

#define UI_UNSET 0xFFFFFFFF

typedef struct {

    // UI elements
    unsigned int borderColor, fillColor;
    unsigned int hoverBorderColor, hoverFillColor;
    unsigned int pressBorderColor, pressFillColor;
    unsigned int activeBorderColor, activeFillColor;
    unsigned int focusBorderColor, focusFillColor;

    // Text
    unsigned int textColor, textHoverColor, textPressColor;
    unsigned int textActiveColor;

    // Desktop
    int taskbar_thickness;
    unsigned int taskbar_color, taskbar_border;
    unsigned int menu_color, menu_border;
    unsigned int desktop_text_color;
    unsigned int desktop_bg_color;
    unsigned int desktop_bg_border_color;

    // Window manager
    unsigned int titlebar_color;
    unsigned int titlebar_border_color;
    unsigned int titlebar_color_focus;
    unsigned int window_body_color;
    unsigned int window_border_color;
} Theme;

extern const Theme dark_theme;
extern const Theme light_theme;
extern const Theme cool_teal;
extern const Theme *active_theme;

static inline unsigned int pick(unsigned int override_val, unsigned int theme_val) {
    return override_val == UI_UNSET ? theme_val : override_val;
}

#endif