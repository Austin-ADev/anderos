#pragma once

struct mb2_framebuffer_tag {
    unsigned int type;      // 8
    unsigned int size;
    unsigned int addr_lo;   // lower 32 bits of physical address
    unsigned int addr_hi;   // upper 32 bits (will be 0 for you)
    unsigned int pitch;
    unsigned int width;
    unsigned int height;
    unsigned char bpp;
    unsigned char format;
    unsigned char reserved[2];
    unsigned int red_mask;
    unsigned int green_mask;
    unsigned int blue_mask;
    unsigned char red_shift;
    unsigned char green_shift;
    unsigned char blue_shift;
    unsigned char reserved2;
} __attribute__((packed));   