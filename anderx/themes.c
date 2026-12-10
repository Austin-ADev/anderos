#include "themes.h"
#include "../andgdi/andgdi.h"

const Theme dark_theme = {
    .bg_color = COL_DARK_GRAY,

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
    .taskbar_thickness = 25,
    .taskbar_color = COL_GRAY, .taskbar_border = COL_DARK_GRAY,
    .menu_color = COL_LIGHT_GRAY, .menu_border = COL_WHITE,
    .desktop_text_color = COL_WHITE,
};

const Theme light_theme = {
    .bg_color = COL_LIGHT_GRAY,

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
    .taskbar_thickness = 60,
    .taskbar_color = COL_LIGHT_BLUE, .taskbar_border = COL_BLUE,
    .menu_color = COL_WHITE, .menu_border = COL_BLACK,
    .desktop_text_color = COL_BLACK,
};

const Theme *active_theme = &dark_theme;