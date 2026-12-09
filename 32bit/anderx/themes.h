#ifndef THEMES_H
#define THEMES_H

#define UI_UNSET 0xFF

typedef struct {
    
    // UI elements
    unsigned char borderColor, fillColor;
    unsigned char hoverBorderColor, hoverFillColor;
    unsigned char pressBorderColor, pressFillColor;
    unsigned char activeBorderColor, activeFillColor;
    unsigned char focusBorderColor, focusFillColor;

    // Text
    unsigned char textColor, textHoverColor, textPressColor;
    unsigned char textActiveColor;
} Theme;

extern const Theme theme_dark;
extern const Theme theme_light;
extern const Theme *active_theme;

static inline unsigned char pick(unsigned char override_val, unsigned char theme_val) {
    return override_val == UI_UNSET ? theme_val : override_val;
}

#endif