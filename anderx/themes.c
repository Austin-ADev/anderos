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

#include "themes.h"
#include "../andgdi/andgdi.h"

const Theme dark_theme = {

    // UI elements
    .borderColor = COL_BLACK, .fillColor = COL_GRAY,
    .hoverBorderColor = COL_BLACK, .hoverFillColor = COL_LIGHT_GRAY,
    .pressBorderColor = COL_BLACK, .pressFillColor = COL_DARK_GRAY,
    .activeBorderColor = COL_BLACK, .activeFillColor = COL_GREEN,
    .focusBorderColor = COL_CYAN, .focusFillColor = COL_LIGHT_GRAY,

    // Text
    .textColor = COL_WHITE, .textHoverColor = COL_WHITE, .textPressColor = COL_WHITE,
    .textActiveColor = COL_BLACK,

    // Desktop
    .taskbar_thickness = 40,
    .taskbar_color = COL_GRAY, .taskbar_border = COL_SLIGHTLY_DARKER_THAN_LIGHT_GRAY,
    .menu_color = COL_LIGHT_GRAY, .menu_border = COL_WHITE,
    .desktop_text_color = COL_WHITE,
    .desktop_bg_color = COL_DARK_GRAY,
    .desktop_bg_border_color = COL_BLACK,

    // Window manager
    .titlebar_color = 0x00007272,
    .titlebar_border_color = COL_BLACK,
    .titlebar_color_focus = 0x00005454,
    .window_body_color = 0x00FFFFFF,
    .window_border_color = COL_BLACK
};

const Theme light_theme = {

    // UI elements
    .borderColor = COL_WHITE, .fillColor = COL_GRAY,
    .hoverBorderColor = COL_WHITE, .hoverFillColor = COL_LIGHT_GRAY,
    .pressBorderColor = COL_WHITE, .pressFillColor = COL_DARK_GRAY,
    .activeBorderColor = COL_WHITE, .activeFillColor = COL_GREEN,
    .focusBorderColor = COL_CYAN, .focusFillColor = COL_LIGHT_GRAY,

    // Text
    .textColor = COL_WHITE, .textHoverColor = COL_WHITE, .textPressColor = COL_WHITE,
    .textActiveColor = COL_BLACK,

    // Desktop
    .taskbar_thickness = 40,
    .taskbar_color = COL_LIGHT_BLUE, .taskbar_border = COL_BLUE,
    .menu_color = COL_WHITE, .menu_border = COL_BLACK,
    .desktop_text_color = COL_BLACK,
    .desktop_bg_color = COL_DARK_GRAY,
    .desktop_bg_border_color = COL_BLACK,

    // Window manager
    .titlebar_color = 0x00007272,
    .titlebar_border_color = COL_BLACK,
    .titlebar_color_focus = 0x00005454,
    .window_body_color = 0x00FFFFFF,
    .window_border_color = COL_BLACK
};

const Theme cool_teal = {
    // UI elements
    .borderColor = COL_BLACK, .fillColor = COL_COOL_TEAL,
    .hoverBorderColor = COL_BLACK, .hoverFillColor = 0x0000d7d7,
    .pressBorderColor = COL_BLACK, .pressFillColor = 0x00006e6e,
    .activeBorderColor = COL_BLACK, .activeFillColor = COL_GREEN,
    .focusBorderColor = COL_CYAN, .focusFillColor = COL_LIGHT_GRAY,

    // Text
    .textColor = COL_WHITE, .textHoverColor = COL_WHITE, .textPressColor = COL_WHITE,
    .textActiveColor = COL_BLACK,

    // Desktop
    .taskbar_thickness = 40,
    .taskbar_color = 0x00005454, .taskbar_border = 0x00007272,
    .menu_color = COL_COOL_TEAL, .menu_border = COL_BLACK,
    .desktop_text_color = COL_BLACK,
    .desktop_bg_color = 0x00237b7b,
    .desktop_bg_border_color = COL_BLACK,

    // Window manager
    .titlebar_color = 0x00007272,
    .titlebar_border_color = COL_BLACK,
    .titlebar_color_focus = 0x00005454,
    .window_body_color = 0x00FFFFFF,
    .window_border_color = COL_BLACK
};


const Theme *active_theme = &cool_teal;