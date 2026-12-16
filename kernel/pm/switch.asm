[BITS 32]
global context_switch

section .text
context_switch:
    ; Push general registers onto the stack
    pushad

    ; Now, everything has shifted down 32 bytes:
    ; where to return = esp + 32
    ; old_esp = esp + 36
    ; new_esp = esp + 40

    ; Save this ESP by assigning *old_esp
    mov eax, [esp + 36]
    mov [eax], esp

    ; Get new_esp
    mov eax, [esp + 40]
    mov esp, eax

    ; Restore the other process's registers from the stack.
    popad

    ; Return address from the stack of the other process
    ret

section .note.GNU-stack noalloc noexec nowrite progbits