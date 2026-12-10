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