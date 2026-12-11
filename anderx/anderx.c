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

#include "anderx.h"
#include "themes.h"
#include "../andgdi/andgdi.h"
#include "../mouse.h"
#include "../utils.h"
#include "../icons.h"

// UI elements from primitive functions in AndGDI!


void draw_button(Button *btn) {
    btn->was_clicked = 0;
    const Theme *t = active_theme;

    int hovered = point_in_rect(mouse_x, mouse_y, btn->x, btn->y, btn->w, btn->h);

    if (hovered) {
        ui_hovered = 1;
        if (mouse_left && !btn->was_left_down)
            btn->was_clicked = 1;
    }

    unsigned int fill, border, text_color;
    if (hovered && mouse_left) {
        fill   = pick(btn->pressFillColor,   t->pressFillColor);
        border = pick(btn->pressBorderColor, t->pressBorderColor);
        text_color = pick(btn->textPressColor, t->textPressColor);
    } else if (hovered) {
        fill   = pick(btn->hoverFillColor,   t->hoverFillColor);
        border = pick(btn->hoverBorderColor, t->hoverBorderColor);
        text_color = pick(btn->textHoverColor, t->textHoverColor);
    } else {
        fill   = pick(btn->fillColor,   t->fillColor);
        border = pick(btn->borderColor, t->borderColor);
        text_color = pick(btn->textColor, t->textColor);
    }

    draw_rectangle(btn->x, btn->y, btn->w, btn->h, true, border, fill);

    int len = 0;
    while (btn->text[len] != '\0') len++;
    draw_string(btn->text, btn->x + (btn->w - len*8)/2, btn->y + (btn->h - 8)/2, text_color);

    btn->was_left_down = mouse_left;
}

Button button_new(int x, int y, int w, int h, const char *text) {
    Button btn;
    memset(&btn, 0xFF, sizeof btn);
    btn.x = x; btn.y = y; btn.w = w; btn.h = h;
    btn.text = text;
    btn.was_clicked = 0;
    btn.was_left_down = 0;
    return btn;
}

void draw_toggle_button(ToggleButton *tglbtn) {
    tglbtn->was_clicked = 0;

    const Theme *t = active_theme;

    int hovered = point_in_rect(mouse_x, mouse_y, tglbtn->x, tglbtn->y, tglbtn->w, tglbtn->h);

    if (hovered && mouse_left && !tglbtn->was_left_down) {
        tglbtn->was_clicked = 1;
        tglbtn->isActive = !tglbtn->isActive;
    }

    const char *label;
    unsigned int fill, border, text_color;

    if (tglbtn->isActive) {
        label      = tglbtn->textActive;
        fill       = pick(tglbtn->activeFillColor,   t->activeFillColor);
        border     = pick(tglbtn->activeBorderColor, t->activeBorderColor);
        text_color = pick(tglbtn->textActiveColor,   t->textActiveColor);
    } else {
        label      = tglbtn->text;
        fill       = pick(tglbtn->fillColor,   t->fillColor);
        border     = pick(tglbtn->borderColor, t->borderColor);
        text_color = pick(tglbtn->textColor,   t->textColor);
    }

    // Hover/press override
    if (hovered && mouse_left) {
        fill   = pick(tglbtn->pressFillColor,   t->pressFillColor);
        border = pick(tglbtn->pressBorderColor, t->pressBorderColor);
    } else if (hovered) {
        fill   = pick(tglbtn->hoverFillColor,   t->hoverFillColor);
        border = pick(tglbtn->hoverBorderColor, t->hoverBorderColor);
    }

    draw_rectangle(tglbtn->x, tglbtn->y, tglbtn->w, tglbtn->h, true, border, fill);

    int len = 0;
    while (label[len] != '\0') len++;
    int text_x = tglbtn->x + (tglbtn->w - (len * 8)) / 2;
    int text_y = tglbtn->y + (tglbtn->h - 8) / 2;
    draw_string(label, text_x, text_y, text_color);

    tglbtn->was_left_down = mouse_left;
}

ToggleButton toggle_button_new(int x, int y, int w, int h, const char *text, const char *textActive) {
    ToggleButton tglbtn;
    memset(&tglbtn, 0xFF, sizeof tglbtn);
    tglbtn.x = x; tglbtn.y = y; tglbtn.w = w; tglbtn.h = h;
    tglbtn.text = text;
    tglbtn.textActive = textActive;
    tglbtn.was_clicked = 0;
    tglbtn.was_left_down = 0;
    tglbtn.isActive = false;
    return tglbtn;
}


void draw_toggle_icon_button(ToggleIconButton *tglicnbtn) {
    tglicnbtn->was_clicked = 0;

    const Theme *t = active_theme;

    int hovered = point_in_rect(mouse_x, mouse_y, tglicnbtn->x, tglicnbtn->y, tglicnbtn->w, tglicnbtn->h);

    if (hovered && mouse_left && !tglicnbtn->was_left_down) {
        tglicnbtn->was_clicked = 1;
        tglicnbtn->isActive = !tglicnbtn->isActive;
    }

    // Get colors from theme, but still allowing overides
    unsigned int fill, border;
    if (tglicnbtn->isActive) {
        fill   = pick(tglicnbtn->activeFillColor,   t->activeFillColor);
        border = pick(tglicnbtn->activeBorderColor,   t->activeBorderColor);
    } else {
        fill   = pick(tglicnbtn->fillColor,   t->fillColor);
        border = pick(tglicnbtn->borderColor,   t->borderColor);
    }

    if (hovered && mouse_left) {
        fill   = pick(tglicnbtn->pressFillColor,   t->pressFillColor);
        border = pick(tglicnbtn->pressBorderColor,   t->pressBorderColor);
    } else if (hovered) {
        fill   = pick(tglicnbtn->hoverFillColor,   t->hoverFillColor);
        border = pick(tglicnbtn->hoverBorderColor,   t->hoverBorderColor);
    }

    draw_rectangle(tglicnbtn->x, tglicnbtn->y, tglicnbtn->w, tglicnbtn->h, true, border, fill);

    // Pick icon based on if active state is true
    unsigned int *current_icon;

    // Load with the right icon
    if (tglicnbtn->isActive)
        current_icon = tglicnbtn->iconActive;
    else
        current_icon = tglicnbtn->icon;
    
    // Pick icon, and use hover and press icons if they aren't NULL
    if (hovered && mouse_left) {
        if (tglicnbtn->iconPress)
            current_icon = tglicnbtn->iconPress;
    } else if (hovered) {
        if (tglicnbtn->iconHover)
            current_icon = tglicnbtn->iconHover;
    }

    int start_x = tglicnbtn->x + (tglicnbtn->w - tglicnbtn->iconW) / 2;
    int start_y = tglicnbtn->y + (tglicnbtn->h - tglicnbtn->iconH) / 2;

    // Check if it is a color or themed icon
    if (tglicnbtn->format == ICON_COLOR) {
        unsigned int *color_icon = (unsigned int *)current_icon;
        
        for (int row = 0; row < tglicnbtn->iconH; row++) {
            for (int col = 0; col < tglicnbtn->iconW; col++) {
                unsigned int color = color_icon[row * tglicnbtn->iconW + col];
                
                // 0xFFFF00FF is a transparent pixel
                if (color != 0xFFFF00FF) { 
                    int sx = start_x + col;
                    int sy = start_y + row;
                    if (sx >= 0 && sx < (int)fb_width() && sy >= 0 && sy < (int)fb_height()) {
                        draw_pixel(sx, sy, color);
                    }
                }
            }
        }
    } else {
        // Type that gets switched
        unsigned char *theme_icon = (unsigned char *)current_icon;
        
        for (int row = 0; row < tglicnbtn->iconH; row++) {
            for (int col = 0; col < tglicnbtn->iconW; col++) {
                unsigned char idx = theme_icon[row * tglicnbtn->iconW + col];
                
                // 0 is transparent
                if (idx != 0) { 
                    // 1 is black, 2 is white
                    unsigned int color = (idx == 1) ? COL_BLACK : COL_WHITE;
                    
                    // Invert for dark theme
                    if (active_theme == &dark_theme) {
                        if (color == COL_BLACK) color = COL_WHITE;
                        else if (color == COL_WHITE) color = COL_BLACK;
                    }
                    
                    int sx = start_x + col;
                    int sy = start_y + row;
                    if (sx >= 0 && sx < (int)fb_width() && sy >= 0 && sy < (int)fb_height()) {
                        draw_pixel(sx, sy, color);
                    }
                }
            }
        }
    }

    tglicnbtn->was_left_down = mouse_left;
}

ToggleIconButton toggle_icon_button_new(int x, int y, int w, int h, unsigned int *icon, unsigned int *iconActive, int iconW, int iconH) {
    ToggleIconButton tglicnbtn;
    memset(&tglicnbtn, 0xFF, sizeof tglicnbtn);
    tglicnbtn.x = x;
    tglicnbtn.y = y;
    tglicnbtn.w = w;
    tglicnbtn.h = h;
    tglicnbtn.icon = icon;
    tglicnbtn.iconHover = NULL;
    tglicnbtn.iconPress = NULL;
    tglicnbtn.iconActive = iconActive;
    tglicnbtn.iconW = iconW;
    tglicnbtn.iconH = iconH;
    tglicnbtn.was_clicked = 0;
    tglicnbtn.was_left_down = 0;
    tglicnbtn.isActive = false;
    return tglicnbtn;
}

void draw_icon_button(IconButton *icnbtn) {
    icnbtn->was_clicked = 0;

    const Theme *t = active_theme;

    int hovered = point_in_rect(mouse_x, mouse_y, icnbtn->x, icnbtn->y, icnbtn->w, icnbtn->h);

    if (hovered) {
        ui_hovered = 1;
        if (mouse_left && !icnbtn->was_left_down)
            icnbtn->was_clicked = 1;
    }
    // Pick colors via theme
    unsigned int fill, border;
    if (hovered && mouse_left) {
        fill   = pick(icnbtn->pressFillColor,   t->pressFillColor);
        border = pick(icnbtn->pressBorderColor, t->pressBorderColor);
    } else if (hovered) {
        fill   = pick(icnbtn->hoverFillColor,   t->hoverFillColor);
        border = pick(icnbtn->hoverBorderColor, t->hoverBorderColor);
    } else {
        fill   = pick(icnbtn->fillColor,   t->fillColor);
        border = pick(icnbtn->borderColor, t->borderColor);
    }

    draw_rectangle(icnbtn->x, icnbtn->y, icnbtn->w, icnbtn->h, true, border, fill);

    // Pick the icon
    // unsigned int *current_icon;
    // if (hovered && mouse_left)
    //     current_icon = icnbtn->iconPress;
    // else if (hovered)
    //     current_icon = icnbtn->iconHover;
    // else
    //     current_icon = icnbtn->icon;

    void *current_icon = icnbtn->icon; 
    if (hovered && mouse_left && icnbtn->iconPress) 
        current_icon = icnbtn->iconPress;
    else if (hovered && icnbtn->iconHover) 
        current_icon = icnbtn->iconHover;

    int start_x = icnbtn->x + (icnbtn->w - icnbtn->iconW) / 2;
    int start_y = icnbtn->y + (icnbtn->h - icnbtn->iconH) / 2;

    // Check if it is a color or themed icon
    if (icnbtn->format == ICON_COLOR) {
        unsigned int *color_icon = (unsigned int *)current_icon;
        
        for (int row = 0; row < icnbtn->iconH; row++) {
            for (int col = 0; col < icnbtn->iconW; col++) {
                unsigned int color = color_icon[row * icnbtn->iconW + col];
                
                // 0xFFFF00FF is a transparent pixel
                if (color != 0xFFFF00FF) { 
                    int sx = start_x + col;
                    int sy = start_y + row;
                    if (sx >= 0 && sx < (int)fb_width() && sy >= 0 && sy < (int)fb_height()) {
                        draw_pixel(sx, sy, color);
                    }
                }
            }
        }
    } else {
        // Type that gets switched
        unsigned char *theme_icon = (unsigned char *)current_icon;
        
        for (int row = 0; row < icnbtn->iconH; row++) {
            for (int col = 0; col < icnbtn->iconW; col++) {
                unsigned char idx = theme_icon[row * icnbtn->iconW + col];
                
                // 0 is now transparent!
                if (idx != 0) { 
                    // 1 is black, 2 is white
                    unsigned int color = (idx == 1) ? COL_BLACK : COL_WHITE;
                    
                    // Invert for dark theme
                    if (active_theme == &dark_theme) {
                        if (color == COL_BLACK) color = COL_WHITE;
                        else if (color == COL_WHITE) color = COL_BLACK;
                    }
                    
                    int sx = start_x + col;
                    int sy = start_y + row;
                    if (sx >= 0 && sx < (int)fb_width() && sy >= 0 && sy < (int)fb_height()) {
                        draw_pixel(sx, sy, color);
                    }
                }
            }
        }
    }
    icnbtn->was_left_down = mouse_left;
}   

IconButton icon_button_new(int x, int y, int w, int h, unsigned int *icon, unsigned int *iconHover, unsigned int *iconPress, int iconW, int iconH) {
    IconButton icnbtn;
    memset(&icnbtn, 0xFF, sizeof icnbtn);
    icnbtn.x = x; icnbtn.y = y; icnbtn.w = w; icnbtn.h = h;
    icnbtn.icon = icon;
    icnbtn.iconHover = iconHover;
    icnbtn.iconPress = iconPress;
    icnbtn.iconW = iconW;
    icnbtn.iconH = iconH;
    icnbtn.was_clicked = 0;
    icnbtn.was_left_down = 0;
    return icnbtn;
}

void draw_textbox(TextBox *tb) {
    const Theme *t = active_theme;

    int hovered = point_in_rect(mouse_x, mouse_y, tb->x, tb->y, tb->w, tb->h);

    if (hovered) {
        ui_hovered = 1;
        static int last_mouse = 0;
        if (mouse_left && !last_mouse)
            tb->is_focused = 1;
        last_mouse = mouse_left;
    } else {
        static int last_mouse = 0;
        if (mouse_left && !last_mouse)
            tb->is_focused = 0;
        last_mouse = mouse_left;
    }

    if (tb->is_focused) {
        char c = poll_key();
        if (c != 0) {
            if (c == '\b') {
                if (tb->text_len > 0) {
                    tb->text_len--;
                    tb->text[tb->text_len] = '\0';
                }
            } else if (c >= 32 && c <= 126 && tb->text_len < 63) {
                tb->text[tb->text_len] = c;
                tb->text_len++;
                tb->text[tb->text_len] = '\0';
            }
        }
    }

    unsigned int fill, border, text_color;
    if (tb->is_focused) {
        fill       = pick(tb->focusFillColor,   t->focusFillColor);
        border     = pick(tb->focusBorderColor, t->focusBorderColor);
        text_color = pick(tb->textColor,        t->textColor);
    } else {
        fill       = pick(tb->fillColor,   t->fillColor);
        border     = pick(tb->borderColor, t->borderColor);
        text_color = pick(tb->textColor,   t->textColor);
    }

    draw_rectangle(tb->x, tb->y, tb->w, tb->h, true, border, fill);
    draw_string(tb->text, tb->x + 5, tb->y + (tb->h - 8) / 2, text_color);

    if (tb->is_focused) {
        int blinker_x = tb->x + 5 + (tb->text_len * 8);
        int blinker_y = tb->y + (tb->h - 8) / 2;
        draw_rectangle(blinker_x, blinker_y, 2, 8, true, text_color, text_color);
    }
}   

TextBox textbox_new(int x, int y, int w, int h, const char *initial_text) {
    TextBox tb;
    memset(&tb, 0xFF, sizeof tb);
    tb.x = x; tb.y = y; tb.w = w; tb.h = h;
    tb.text_len = 0;
    tb.is_focused = 0;
    if (initial_text) {
        int i = 0;
        while (initial_text[i] && i < 63) {
            tb.text[i] = initial_text[i];
            i++;
        }
        tb.text[i] = '\0';
        tb.text_len = i;
    }
    return tb;
}   

void draw_label(Label *lb) {
    const Theme *t = active_theme;
    draw_string(lb->text, lb->x, lb->y, pick(lb->textColor, t->textColor));
}   

Label label_new(int x, int y, const char *text) {
    Label lb;
    memset(&lb, 0xFF, sizeof lb);
    lb.x = x; lb.y = y;
    lb.text = text;
    return lb;
}

// TODO: Add checkbox and other "nessary" UI elements