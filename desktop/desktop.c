#include "desktop.h"
#include "../andgdi/andgdi.h"
#include "../anderx/anderx.h"
#include "../anderx/wm.h"
#include "../icons.h"
#include "../mouse.h"
#include "../utils.h"

void init_desktop(Framebuffer fb) {
    init_gui(fb);
    mouse_init();
    draw_desktop();
}

void draw_desktop() {


    // Create the UI elements ONCE before the loop
    Button button1 = {
        .x = 50, .y = 50, .w = 100, .h = 30,
        .text = "Play",
        .borderColor = COL_WHITE, .fillColor = COL_BLUE,
        .hoverBorderColor = COL_WHITE, .hoverFillColor = COL_RED,
        .pressBorderColor = COL_RED, .pressFillColor = COL_WHITE,
        .was_clicked = 0, .was_left_down = 0
    };

    ToggleButton togglebuttontest = {
        .x = 170, .y = 50, .w = 100, .h = 30,
        .text = "OFF",
        .textActive = "ON",
        .borderColor = COL_WHITE, .fillColor = COL_GRAY,
        .hoverBorderColor = COL_WHITE, .hoverFillColor = COL_LIGHT_GRAY,
        .pressBorderColor = COL_BLACK, .pressFillColor = COL_DARK_GRAY,
        .activeBorderColor = COL_BLACK, .activeFillColor = COL_GREEN,
        .textColor = COL_BLACK, .textHoverColor = COL_BLACK, .textPressColor = COL_BLACK,
        .textActiveColor = COL_BLACK,
        .was_clicked = 0, .was_left_down = 0,
        .isActive = false,
    };

    TextBox name_box = {
        .x = 50, .y = 120, .w = 200, .h = 20,
        .text = "you can type here!",
        .text_len = 0,
        .is_focused = 0,
        .borderColor = COL_WHITE, .fillColor = COL_BLACK,
        .focusBorderColor = COL_GREEN, .focusFillColor = COL_BLACK, 
        .textColor = COL_WHITE
    };

    Label label_test = {
        .x = 50, .y = 85,
        .text = "This is a Label Test",
        .textColor = COL_GREEN,
    };

    IconButton icon_button_test = {
        .x = 85, .y = 150,
        .w = 12, .h = 30,
        .iconW = 8, .iconH = 8,
        .icon = (unsigned int *)info_icon, 
        .iconHover = (unsigned int *)restore_icon,
        .iconPress = (unsigned int *)maximize_icon,
        .borderColor = COL_WHITE, .hoverBorderColor = COL_WHITE, .pressBorderColor = COL_WHITE, 
        .fillColor = COL_PURPLE, .hoverFillColor = COL_BROWN, .pressFillColor = COL_BLUE,
        .was_clicked = 0, .was_left_down = 0
    };

    esc_pressed = 0;

    // THE MAIN LOOP
    for (;;) {
        ui_hovered = 0; 
        keyboard_poll();
        clear_graphics();
        
        draw_rectangle(10, 30, 300, 150, true, COL_GRAY, COL_DARK_GRAY);
        draw_string("Welcome, to AnderOS.!", 10, 10, COL_WHITE);

        draw_button(&button1);
        draw_toggle_button(&togglebuttontest);
        draw_textbox(&name_box);
        draw_label(&label_test);
        draw_icon_button(&icon_button_test);

        if (button1.was_clicked) {
            button1.text = "Click!"; 
        }
        
        if (togglebuttontest.was_clicked) {
        }

        render_mouse();

        swap_buffers();
    }
}

void exit_desktop() {
    clear_graphics();
}