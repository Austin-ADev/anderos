/* Copyright (C) 2026 Austin ADev

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details. */

ENTRY(_start)

PHDRS {
  text PT_LOAD FLAGS(5);
  data PT_LOAD FLAGS(6);
}

SECTIONS {
    . = 0x100000;

    .multiboot_header : { KEEP(*(.multiboot_header)) } : text
    .text : { *(.text) } : text
    .rodata : { *(.rodata) } : text

    .data : { *(.data) } : data
    .bss : { *(.bss) } : data
}   