#include "anderx.h"
#include "../andgdi/andgdi.h"
#include "../mouse.h"
#include "../utils.h"

// UI elements from primitive functions in AndGDI!

static int was_left = 0;

int draw_button(int x, int y, int w, int h, unsigned char borderColor, unsigned char fillColor, unsigned char hoverBorderColor, unsigned char hoverFillColor, unsigned char pressBorderColor, unsigned char pressFillColor) {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;
    _Bool isFilled = true;
    clicked = 0;
    
    int hovered = point_in_rect(mouse_x, mouse_y, x, y, w, h);

    if (hovered) {
        // If hovered send signal to change texture
        ui_hovered = 1; 

        if (mouse_left && !was_left) {
            clicked = 1; 
        }
    }

    // Check if button is pressed.
if (hovered && mouse_left) {
        draw_rectangle(x, y, w, h, true, pressBorderColor, pressFillColor);
    } 
    // Check if button is hovered.
    else if (hovered) {
        draw_rectangle(x, y, w, h, true, hoverBorderColor, hoverFillColor);
    } 
    // If nothing else, then keep normal state.
    else {
        draw_rectangle(x, y, w, h, true, borderColor, fillColor);
    }

    was_left = mouse_left;
    return clicked;
}

void draw_textbox(int x, int y, int w, int h, unsigned char borderColor, unsigned char fillColor, unsigned char borderColorFocus, unsigned char fillColorFocus) {
    volatile unsigned char *vga = (volatile unsigned char *)0xA0000;

    int hovered = point_in_rect(mouse_x, mouse_y, x, y, w, h);

    if (hovered) {
        // If hovered send signal to change texture
        ui_hovered = 1; 
    }

    if (hovered && mouse_left) {
        draw_rectangle(x, y, w, h, true, borderColorFocus, fillColorFocus);
    } 
    // Check if button is hovered.
    else if (hovered) {
        draw_rectangle(x, y, w, h, true, borderColor, fillColor);
    } 
    // If nothing else, then keep normal state.
    else {
        draw_rectangle(x, y, w, h, true, borderColor, fillColor);
    }
}