#include "utils.h"
#include "mouse.h"
#include "andgdi/andgdi.h"
#include "anderx/anderx.h"

void mouse_init(void);

void shell_main() {
    char buffer[64];
    int len = 0;
    
    clear_screen();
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
            draw_string("AnderOS UI Engine", 10, 10, 4);

            int message = 0;

            Button button1 = {
                .x = 50, .y = 50, .w = 100, .h = 30,
                .text = "Play",
                .borderColor = 15, .fillColor = 1,
                .hoverBorderColor = 15, .hoverFillColor = 4,
                .pressBorderColor = 4, .pressFillColor = 15,
                .was_clicked = 0, .was_left_down = 0
            };

            Button button2 = {
                .x = 170, .y = 50, .w = 100, .h = 30,
                .text = "Quit",
                .borderColor = 15, .fillColor = 1,
                .hoverBorderColor = 15, .hoverFillColor = 4,
                .pressBorderColor = 4, .pressFillColor = 15,
                .was_clicked = 0, .was_left_down = 0
            };

            TextBox name_box = {
                .x = 50, .y = 120, .w = 200, .h = 20,
                .text = "",
                .text_len = 0,
                .is_focused = 0,
                .borderColor = 15, .fillColor = 0,
                .focusBorderColor = 2, .focusFillColor = 0, .textColor = 4
            };

            esc_pressed = 0;

            while (1) {
                ui_hovered = 0; // Reset hover for this frame

                // Draw UI

                draw_button(&button1);
                draw_button(&button2);
                draw_textbox(&name_box);

                if (button1.was_clicked) {
                    message = 1;
                }
                if (button2.was_clicked) {
                    message = 2;
                }

                if (message == 1) {
                    draw_string("Game Started!", 50, 120, 2);
                } else if (message == 2) {
                    draw_string("Quitting...", 50, 120, 4);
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
            exit_gui();
            clear_screen();

        }else if (buffer[0] != '\0') { 
            // If they just pressed Enter without typing anything, don't complain.
            print_string("Unknown command\n");
        }
    }
}