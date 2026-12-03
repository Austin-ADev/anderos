#include "anderx.h"
#include "../andgdi/andgdi.h"
#include "../mouse.h"
#include "../utils.h"

// UI elements from primitive functions in AndGDI!

// static int was_left = 0;

void draw_button(Button *btn) {
    btn->was_clicked = 0;

    int hovered = point_in_rect(mouse_x, mouse_y, btn->x, btn->y, btn->w, btn->h);

    if (hovered) {
        ui_hovered = 1;

        if (mouse_left && !btn->was_left_down) {
            btn->was_clicked = 1;
        }
    }

    if (hovered && mouse_left) {
        draw_rectangle(btn->x, btn->y, btn->w, btn->h, true, btn->pressBorderColor, btn->pressFillColor);
    } else if (hovered) {
        draw_rectangle(btn->x, btn->y, btn->w, btn->h, true, btn->hoverBorderColor, btn->hoverFillColor);
    } else {
        draw_rectangle(btn->x, btn->y, btn->w, btn->h, true, btn->borderColor, btn->fillColor);
    }

    int len = 0;
    while (btn->text[len] != '\0') len++;
    
    int text_x = btn->x + (btn->w - (len * 8)) / 2;
    int text_y = btn->y + (btn->h - 8) / 2;
    
    draw_string(btn->text, text_x, text_y, 15);

    // Save mouse state for the next frame's edge detection
    btn->was_left_down = mouse_left;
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

draw_label()

// DO THIS NEXT