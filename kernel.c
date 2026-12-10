#include "multiboot2.h"
#include "andgdi/andgdi.h"
#include "mouse.h"
#include "utils.h"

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
            serial_write("init_gui done\r\n");
            break;
        }

        // Protect against infinite loop if size is 0
        if (size == 0) {
            serial_write("ERROR: tag size 0\r\n");
            break;
        }

        // Advance to next tag (size is 8-byte aligned)
        tag_ptr = (unsigned int *)((char *)tag_ptr + ((size + 7) & ~7));
    }

    serial_write("drawing...\r\n");
    draw_string("anderOS booted!", 10, 10, 0x00FFFFFF);
    draw_rectangle(50, 50, 200, 200, true, 0x0000FFFF, 0x000000FF);
    serial_write("draw done, hanging\r\n");

    for (;;) { __asm__ volatile("hlt"); }
}