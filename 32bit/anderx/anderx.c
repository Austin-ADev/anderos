#include "anderx.h"
#include "../andgdi/andgdi.h"
#include "../mouse.h"
#include "../utils.h"
#include "../icons.h"

// UI elements from primitive functions in AndGDI!

// static int was_left = 0;

void draw_button(Button *btn) {
    btn->was_clicked = 0;
    unsigned char text_color;

    int hovered = point_in_rect(mouse_x, mouse_y, btn->x, btn->y, btn->w, btn->h);

    if (hovered) {
        ui_hovered = 1;

        if (mouse_left && !btn->was_left_down) {
            btn->was_clicked = 1;
        }
    }

    if (hovered && mouse_left) {
        draw_rectangle(btn->x, btn->y, btn->w, btn->h, true, btn->pressBorderColor, btn->pressFillColor);
        text_color = btn->textPressColor;
    } else if (hovered) {
        draw_rectangle(btn->x, btn->y, btn->w, btn->h, true, btn->hoverBorderColor, btn->hoverFillColor);
        text_color = btn->textHoverColor;
    } else {
        draw_rectangle(btn->x, btn->y, btn->w, btn->h, true, btn->borderColor, btn->fillColor);
        text_color = btn->textColor;
    }

    int len = 0;
    while (btn->text[len] != '\0') len++;
    
    int text_x = btn->x + (btn->w - (len * 8)) / 2;
    int text_y = btn->y + (btn->h - 8) / 2;
    
    draw_string(btn->text, text_x, text_y, text_color);

    // Save mouse state for the next frame's edge detection
    btn->was_left_down = mouse_left;
}

void draw_icon_button(IconButton *icnbtn) {
    icnbtn->was_clicked = 0;
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;

    int hovered = point_in_rect(mouse_x, mouse_y, icnbtn->x, icnbtn->y, icnbtn->w, icnbtn->h);

    if (hovered) {
        ui_hovered = 1;
        if (mouse_left && !icnbtn->was_left_down) {
            icnbtn->was_clicked = 1;
        }
    }

    if (hovered && mouse_left) {
        draw_rectangle(icnbtn->x, icnbtn->y, icnbtn->w, icnbtn->h, true, icnbtn->pressBorderColor, icnbtn->pressFillColor);
    } else if (hovered) {
        draw_rectangle(icnbtn->x, icnbtn->y, icnbtn->w, icnbtn->h, true, icnbtn->hoverBorderColor, icnbtn->hoverFillColor);
    } else {
        draw_rectangle(icnbtn->x, icnbtn->y, icnbtn->w, icnbtn->h, true, icnbtn->borderColor, icnbtn->fillColor);
    }

    // 1. Select the correct 1D icon pointer
    unsigned char *current_icon;
    if (hovered && mouse_left)
        current_icon = icnbtn->iconPress;
    else if (hovered)
        current_icon = icnbtn->iconHover;
    else
        current_icon = icnbtn->icon;

    // 2. Calculate the centered starting position for the icon
    int start_x = icnbtn->x + (icnbtn->w - icnbtn->iconW) / 2;
    int start_y = icnbtn->y + (icnbtn->h - icnbtn->iconH) / 2;

    // 3. Draw the dynamic icon
    for (int row = 0; row < icnbtn->iconH; row++) {
        for (int col = 0; col < icnbtn->iconW; col++) {
            
            // Flattened 1D array math!
            unsigned char color = current_icon[row * icnbtn->iconW + col]; 
            
            if (color != 2) { // 2 = transparent
                int sx = start_x + col;
                int sy = start_y + row;
                if (sx >= 0 && sx < 320 && sy >= 0 && sy < 200) {
                    vga[sy * 320 + sx] = color;
                }
            }
        }
    }

    icnbtn->was_left_down = mouse_left;
}

void draw_textbox(TextBox *tb) {

    int hovered = point_in_rect(mouse_x, mouse_y, tb->x, tb->y, tb->w, tb->h);

    if (hovered) {
        
        ui_hovered = 1;
        static int last_mouse = 0;

        if (mouse_left && !last_mouse) {
            tb->is_focused = 1;
        }

        last_mouse = mouse_left;
    } else {
        // If the textbox is clicked out of, then loose focus
        static int last_mouse = 0;
        if (mouse_left && !last_mouse) {
            tb->is_focused = 0;
        }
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

    if (tb->is_focused) {
        draw_rectangle(tb->x, tb->y, tb->w, tb->h, true, tb->focusBorderColor, tb->focusFillColor);
    } else if (hovered) {
        draw_rectangle(tb->x, tb->y, tb->w, tb->h, true, tb->borderColor, tb->fillColor);
    } else {
        draw_rectangle(tb->x, tb->y, tb->w, tb->h, true, tb->borderColor, tb->fillColor);
    }

    draw_string(tb->text, tb->x+5, tb->y + (tb->h - 8) / 2, tb->textColor);

    if (tb->is_focused) {
        int blinker_x = tb->x + 5 + (tb->text_len * 8);
        int blinker_y = tb->y + (tb->h - 8) / 2;
        draw_rectangle(blinker_x, blinker_y, 2, 8, true, tb->textColor, tb->textColor);
    }
}

void draw_label(Label *lb) {
    draw_string(lb->text, lb->x, lb->y, lb->textColor);
}

