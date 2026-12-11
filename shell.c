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

#include "utils.h"
#include "mouse.h"
#include "andgdi/andgdi.h"
#include "anderx/anderx.h"
#include "desktop/desktop.h"
#include "icons.h"

void mouse_init(void);

void shell_main() {
    char buffer[64];
    int len = 0;
    
    clear_screen();
    clear_graphics();
    print_string("AnderOS 32-bit VGA/keyboard Driver\n");
    print_string("Welcome to the Shell!\n");
    
    
    while (1) {
        print_string("> ");
        len = 0; // Reset buffer length for the new command
        
        // Inner loop: Read keys until Enter is pressed
        while (1) {
            char c = get_key();
            
            if (c == '\n') {
                buffer[len] = '\0'; // Null terminate the string
                print_char('\n');
                break;              // Break out of the inner loop

            } else if (c == '\b') {
                if (len > 0) {
                    len--;
                    cursor_x--;
                    print_char(' ');
                    cursor_x--; 
                    move_cursor();

                }
            } else if (c != 0) {      // If it's a normal key
                if (len < 63) {
                    buffer[len] = c; 
                    len++; 
                    print_char(c); 
                }
            }
        }
        if (strcmp(buffer, "help") == 0) {
            print_string("Commands:\n");
            print_string("  hello  - says hello\n");
            print_string("  about  - about the OS\n");
            print_string("  cls    - clear screen\n");
            print_string("  reboot - restart the computer\n");
            print_string("  uptime - time the bios took to get into 32 bit, and boot.\n");
            print_string("  gui - launch the experimental VGA gui.\n");
            
        } else if (strcmp(buffer, "hello") == 0) {
            print_string("Hello!\n");

        } else if (strcmp(buffer, "cls") == 0) {
            print_string("Clearing...\n");
            clear_screen();
        
        } else if (strcmp(buffer, "beep") == 0) {
            print_string("beeping...\n");
            beep_1000hz();

        } else if (strcmp(buffer, "about") == 0) {
            print_string("This is a 32 bit custom os made by Austin ADev. This is AnderDOS, a DOS version of AnderOS\n");

        } else if (strcmp(buffer, "reboot") == 0) {
            print_string("Rebooting...\n");
            reboot();
        } else if (strcmp(buffer, "uptime") == 0) {
            uptime();

        } else if (strcmp(buffer, "gui") == 0) {
            print_string("Switching to graphics mode...\n");
            
            for(volatile int i=0; i<10000000; i++); 
            
            init_gui();
            mouse_init();
            
            // Draw background
            draw_rectangle(10, 30, 300, 150, true, 1, 4);
            draw_string("Welcome, to AnderOS.!", 10, 10, 4);

            int message = 0;

            // Button button1 = {
            //     .x = 50, .y = 50, .w = 100, .h = 30,
            //     .text = "Play",
            //     .borderColor = 15, .fillColor = COL_LIGHT_GREEN,
            //     .hoverBorderColor = 15, .hoverFillColor = 4,
            //     .pressBorderColor = 4, .pressFillColor = 15,
            //     .was_clicked = 0, .was_left_down = 0
            // };

            Button b = button_new(50, 50, 100, 30, "Theme Button!");

            ToggleIconButton ti = toggle_icon_button_new(100, 125, 12, 12, (unsigned char *)maximize_icon, (unsigned char *)restore_icon,8, 8);



            ToggleButton togglebuttontest = {
                .x = 170, .y = 50, .w = 100, .h = 30,
                .text = "OFF",
                .textActive = "ON",
                .borderColor = COL_BLACK, .fillColor = COL_GRAY,
                .hoverBorderColor = COL_GREEN, .hoverFillColor = COL_LIGHT_GRAY,
                .pressBorderColor = COL_BLACK, .pressFillColor = COL_DARK_GRAY,
                .activeBorderColor = COL_BLACK, .activeFillColor = COL_GREEN,
                .textColor = COL_BLUE, .textHoverColor = COL_LIGHT_BLUE, .textPressColor = COL_LIGHT_GREEN,
                .textColor = COL_LIGHT_CYAN, .textHoverColor = COL_LIGHT_RED, .textPressColor = COL_MAGENTA,
                .textActiveColor = COL_CYAN,
                .was_clicked = 0, .was_left_down = 0,
                .isActive = false,
            };

            TextBox name_box = {
                .x = 50, .y = 120, .w = 100, .h = 20,
                .text = "Hello",
                .text_len = 0,
                .is_focused = 0,
                .borderColor = COL_BLACK, .fillColor = COL_GRAY,
                .focusBorderColor = COL_CYAN, .focusFillColor = COL_LIGHT_GRAY, .textColor = COL_WHITE,
            };

            TextBox name_box2 = {
                .x = 160, .y = 120, .w = 130, .h = 20,
                .text = "Hello again!",
                .text_len = 13,
                .is_focused = 0,
                .borderColor = COL_BLACK, .fillColor = COL_GRAY,
                .focusBorderColor = COL_CYAN, .focusFillColor = COL_GRAY, .textColor = COL_WHITE,
            };

            Label label_test = {
                .x = 50, .y = 85,
                .text = "This is a Label Test",
                .textColor = 2,
            };

            IconButton icon_button_test = {
                .x = 85, .y = 90,
                .w = 12, .h = 12,
                .iconW = 8, .iconH = 8,
                .icon = (unsigned char *)clock_icon, 
                .iconHover = (unsigned char *)restore_icon,
                .iconPress = (unsigned char *)maximize_icon,
                .borderColor = 0, .hoverBorderColor = 0, .pressBorderColor = 0, 
                .fillColor = COL_BLUE, .hoverFillColor = COL_LIGHT_BLUE, .pressFillColor = COL_CYAN,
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
                .fillColor = COL_PURPLE, .hoverFillColor = 6, .pressFillColor = 1, .activeFillColor = 4,
                .was_clicked = 0, .was_left_down = 0,
                .isActive = false,
            };

            esc_pressed = 0;

            while (1) {
                ui_hovered = 0; // Reset hover for this frame

                // Draw UI

                draw_button(&b);
                draw_toggle_button(&togglebuttontest);
                draw_textbox(&name_box);
                draw_textbox(&name_box2);
                draw_label(&label_test);
                draw_icon_button(&icon_button_test);
                draw_toggle_icon_button(&ti);

                if (b.was_clicked) {
                    message = 1;
                }
                if (togglebuttontest.was_clicked) {
                    message = 2;
                }

                if (message == 1) {
                    strcpy(name_box.text, "Clicked!");
                    name_box.text_len = 8;
                } else if (message == 2) {
                    togglebuttontest.text == "ON";
                }

                // Render mouse (this calls mouse_handler inside)
                render_mouse();

                // Check for ESC key directly!
                unsigned char status = inb(0x64);
                if ((status & 1) && !(status & 0x20)) {
                    unsigned char scancode = inb(0x60);
                    if (scancode == 0x01) { // 0x01 is ESC
                        break;
                    }
                }
            }
            
            clear_screen();
            // exit_gui();
            clear_screen();

        }else if (buffer[0] != '\0') { 
            // If they just pressed Enter without typing anything, don't complain.
            print_string("Unknown command\n");
        }
    }
}