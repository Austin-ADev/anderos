[BITS 16]
[ORG 0x7C00]

start:
    xor ax, ax
    mov ds, ax
    mov es, ax

    ; Save the drive number the BIOS gave us
    mov [boot_drive], dl

    ; Read 15 sectors from disk to 0x10000
    mov ah, 0x02
    mov al, 40              
    mov ch, 0               
    mov cl, 2               
    mov dh, 0               
    mov dl, [boot_drive]    ; <--- THE FIX
    mov bx, 0x1000          
    mov es, bx
    mov bx, 0
    int 0x13
    jc  disk_error

    ; Enable A20 Line
    mov ax, 0x2401
    int 0x15

    ; Load GDT and enter 32-bit
    cli
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp dword 0x08:0x10000

disk_error:
    mov si, msg_err
    call print
hang:
    jmp hang

print:
    mov ah, 0x0E
.loop:
    lodsb
    test al, al
    jz .done
    int 0x10
    jmp .loop
.done:
    ret

msg_err db 'Disk error!', 0
boot_drive db 0

gdt_start:
    dq 0x0000000000000000
gdt_code:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10011010b
    db 11001111b
    db 0x00
gdt_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

times 510 - ($ - $$) db 0
dw 0xAA55