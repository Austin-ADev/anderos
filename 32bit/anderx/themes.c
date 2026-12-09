#include "themes.h"
#include "../andgdi/andgdi.h"

const Theme theme_dark = {

    // UI elements
    .borderColor = COL_BLACK, .fillColor = COL_GRAY,
    .hoverBorderColor = COL_BLACK, .hoverFillColor = COL_LIGHT_GRAY,
    .pressBorderColor = COL_BLACK, .pressFillColor = COL_DARK_GRAY,
    .activeBorderColor = COL_BLACK, .activeFillColor = COL_GREEN,
    .focusBorderColor = COL_CYAN, .focusFillColor = COL_LIGHT_GRAY,

    // Text
    .textColor = COL_WHITE, .textHoverColor = COL_WHITE, .textPressColor = COL_WHITE,
    .textActiveColor = COL_BLACK,
};

const Theme theme_light = {

    // UI elements
    .borderColor = COL_WHITE, .fillColor = COL_GRAY,
    .hoverBorderColor = COL_WHITE, .hoverFillColor = COL_LIGHT_GRAY,
    .pressBorderColor = COL_WHITE, .pressFillColor = COL_DARK_GRAY,
    .activeBorderColor = COL_WHITE, .activeFillColor = COL_GREEN,
    .focusBorderColor = COL_CYAN, .focusFillColor = COL_LIGHT_GRAY,

    // Text
    .textColor = COL_WHITE, .textHoverColor = COL_WHITE, .textPressColor = COL_WHITE,
    .textActiveColor = COL_BLACK,
};

const Theme *active_theme = &theme_dark;