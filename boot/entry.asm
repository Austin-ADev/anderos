section .text
global _start
extern kernel_main

_start:
    ; GRUB passes magic in EAX, mbi pointer in EBX
    ; cdecl: push arguments from right to left
    push ebx    ; mbi pointer
    push eax    ; magic number
    
    call kernel_main
    
    cli
.hang:
    hlt
    jmp .hang

section .note.GNU-stack noalloc noexec nowrite progbits