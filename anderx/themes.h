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
} Theme;

extern const Theme dark_theme;
extern const Theme light_theme;
extern const Theme cool_teal;
extern const Theme *active_theme;

static inline unsigned int pick(unsigned int override_val, unsigned int theme_val) {
    return override_val == UI_UNSET ? theme_val : override_val;
}

#endif