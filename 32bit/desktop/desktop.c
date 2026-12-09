#include "desktop.h"
#include "../andgdi/andgdi.h"
#include "../andgdi/font.h"
#include "../anderx/anderx.h"
#include "../anderx/wm.h"
#include "../icons.h"

void init_desktop() {
    init_gui();
    mouse_init();

}

void draw_desktop() {
    // Draw background
    draw_rectangle(10, 30, 300, 150, true, 1, 4);
    draw_string("Welcome, to AnderOS.!", 10, 10, 4);

    int message = 0;

    Button button1 = {
        .x = 50, .y = 50, .w = 100, .h = 30,
        .text = "Play",
        .borderColor = 15, .fillColor = 1,
        .hoverBorderColor = 15, .hoverFillColor = 4,
        .pressBorderColor = 4, .pressFillColor = 15,
        .was_clicked = 0, .was_left_down = 0
        };

        ToggleButton togglebuttontest = {
        .x = 170, .y = 50, .w = 100, .h = 30,
        .text = "Quit",
        .borderColor = 15, .fillColor = 1,
        .hoverBorderColor = 6, .hoverFillColor = 4,
        .pressBorderColor = 4, .pressFillColor = 15,
        .activeBorderColor = 5, .activeFillColor = 1,
        .textColor = 0, .textHoverColor = 2, .textPressColor = 0,
        .textColor = 0, .textHoverColor = 2, .textPressColor = 0,
        .textActiveColor = 0,
        .was_clicked = 0, .was_left_down = 0,
        .isActive = false,
    };

    TextBox name_box = {
        .x = 50, .y = 120, .w = 200, .h = 20,
        .text = "you can type here!",
        .text_len = 0,
        .is_focused = 0,
        .borderColor = 15, .fillColor = 0,
        .focusBorderColor = 2, .focusFillColor = 0, .textColor = 4
    };

    Label label_test = {
        .x = 50, .y = 85,
        .text = "This is a Label Test",
        .textColor = 2,
    };

    IconButton icon_button_test = {
        .x = 85, .y = 90,
        .w = 12, .h = 12, // Made it 20x20 so the 8x8 icon fits nicely
        .iconW = 8, .iconH = 8, // <--- Define the size here!
        .icon = (unsigned char *)info_icon, 
        .iconHover = (unsigned char *)restore_icon,
        .iconPress = (unsigned char *)maximize_icon,
        .borderColor = 0, .hoverBorderColor = 0, .pressBorderColor = 0, 
        .fillColor = 5, .hoverFillColor = 6, .pressFillColor = 1,
        .was_clicked = 0, .was_left_down = 0
    };

    ToggleIconButton toggle_icon_button_test = {
        .x = 100, .y = 100,
        .w = 12, .h = 12,
        .iconW = 8, .iconH = 8,
        .icon = (unsigned char *)maximize_icon, 
        .iconHover = NULL,
        .iconPress = NULL,
        .iconActive = (unsigned char *)restore_icon,
        .borderColor = 0, .hoverBorderColor = 0, .pressBorderColor = 0, .activeBorderColor = 5,
        .fillColor = 5, .hoverFillColor = 6, .pressFillColor = 1, .activeFillColor = 4,
        .was_clicked = 0, .was_left_down = 0,
        .isActive = false,
    };

    esc_pressed = 0;

    while (1) {
        ui_hovered = 0; // Reset hover for this frame

        // Draw UI

        draw_button(&button1);
        draw_toggle_button(&togglebuttontest);
        draw_textbox(&name_box);
        draw_label(&label_test);
        draw_icon_button(&icon_button_test);
        draw_toggle_icon_button(&toggle_icon_button_test);

        if (button1.was_clicked) {
            message = 1;
        }
        if (togglebuttontest.was_clicked) {
            message = 2;
        }

        if (message == 1) {
            button1.text == "Click!";
        } else if (message == 2) {
            togglebuttontest.text == "ON";
        }

        // Render mouse (this calls mouse_handler inside)
        render_mouse();
    }
}

void exit_desktop() {
    clear_screen();
    exit_gui();
    clear_screen();
}