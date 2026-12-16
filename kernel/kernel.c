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

#include "pm/pm.h"
#include "../multiboot2.h"
#include "../andgdi/andgdi.h"
#include "../anderx/anderx.h"
#include "../anderx/wm.h"
#include "../mouse.h"
#include "../utils.h"
#include "../desktop/desktop.h"
#include "../desktop/apps/apps.h"

void serial_write_hex(const char *label, unsigned int val) {
    serial_write(label);
    char buf[9]; // 8 hex digits + null terminator
    for (int i = 7; i >= 0; i--) {
        buf[i] = "0123456789ABCDEF"[(val >> ((7 - i) * 4)) & 0xF];
    }
    buf[8] = 0;
    serial_write(buf);
    serial_write("\r\n");
}

void kernel_main(unsigned int magic, unsigned int mbi) {
    serial_init();
    serial_write("kernel_main entered\r\n");

    // Multiboot2 magic number!
    if (magic != 0x36d76289) {
        serial_write("BAD MAGIC\r\n");
        for (;;) { __asm__ volatile("hlt"); }
    }
    serial_write("magic OK\r\n");

    if (mbi == 0) {
        serial_write("MBI is NULL!\r\n");
        for (;;) { __asm__ volatile("hlt"); }
    }

    // The first tag is at mbi + 8 (skipping total_size and reserved)
    unsigned int *tag_ptr = (unsigned int *)(mbi + 8);

    for (;;) {
        unsigned int type = tag_ptr[0];
        unsigned int size = tag_ptr[1];

        if (type == 0) {
            serial_write("Reached end tag\r\n");
            break;
        }

        if (type == 8) {
            struct mb2_framebuffer_tag *fb_tag = (struct mb2_framebuffer_tag *)tag_ptr;
            serial_write("found fb tag\r\n");
            serial_write_hex("addr: ", fb_tag->addr_lo);
            serial_write_hex("pitch: ", fb_tag->pitch);
            serial_write_hex("w: ", fb_tag->width);
            serial_write_hex("h: ", fb_tag->height);

            Framebuffer fb = {
                .pixels = (volatile unsigned int *)fb_tag->addr_lo,
                .width  = fb_tag->width,
                .height = fb_tag->height,
                .pitch  = fb_tag->pitch
            };

            init_gui(fb);
            mouse_init();
            wm_init();

            pm_init();
            pm_spawn(desktop_main);   // PID 1, slot 0
            pm_spawn(demo_main);   // PID 2, slot 1
            int a = pm_spawn(demo_main2);   // PID 3, slot 2
            pm_spawn(demo_main3);   // PID 4, slot 3

            pm_yield(); 

        }

        // Protect against infinite loop if it is 0
        if (size == 0) {
            serial_write("ERROR: tag size 0\r\n");
            break;
        }

        // Advance to next tag
        tag_ptr = (unsigned int *)((char *)tag_ptr + ((size + 7) & ~7));
    }

    for (;;) { __asm__ volatile("hlt"); }
}