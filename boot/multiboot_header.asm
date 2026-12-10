section .multiboot_header
header_start:
    dd 0xe85250d6                ; magic number (multiboot 2)
    dd 0                         ; architecture 0 (protected mode i386)
    dd header_end - header_start ; header length
    ; checksum
    dd 0x100000000 - (0xe85250d6 + 0 + (header_end - header_start))

    ; --- Framebuffer Tag ---
    align 8
    dw 5        ; type 5 = framebuffer
    dw 0        ; flags
    dd 20       ; size
    dd 1024     ; width
    dd 768      ; height
    dd 32       ; depth (bits per pixel)

    ; required end tag
    align 8
    dw 0    ; type
    dw 0    ; flags
    dd 8    ; size
header_end:

section .note.GNU-stack noalloc noexec nowrite progbits   