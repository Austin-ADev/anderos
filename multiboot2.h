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