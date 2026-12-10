#ifndef THEMES_H
#define THEMES_H

#define UI_UNSET 0xFF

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
} Theme;

extern const Theme theme_dark;
extern const Theme theme_light;
extern const Theme *active_theme;

static inline unsigned int pick(unsigned int override_val, unsigned int theme_val) {
    return override_val == UI_UNSET ? theme_val : override_val;
}

#endif