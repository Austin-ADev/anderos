[BITS 16]
[ORG 0x7C00]

start:
    xor ax, ax
    mov ds, ax
    mov es, ax

    ; save boot drive number BIOS gave us in DL
    mov [boot_drive], dl

    mov si, msg_loading
    call print

    ; ---- reset disk ----
    mov ah, 0x00
    mov dl, [boot_drive]
    int 0x13

    ; ---- read kernel from disk into memory ----
    ; CHS = cylinder 0, head 0, starting sector 2
    ; read N sectors to ES:BX = 0x0000:0x7E00
    mov ah, 0x02            ; read sectors function
    mov al, KERNEL_SECTORS  ; how many sectors (update as kernel grows)
    mov ch, 0               ; cylinder 0
    mov cl, 2               ; starting sector (1-based; 2 = right after boot sector)
    mov dh, 0               ; head 0
    mov dl, [boot_drive]    ; drive BIOS booted from
    mov bx, 0x7E00          ; load address (ES:BX)
    int 0x13
    jc  disk_error          ; carry flag set = error

    ; ---- jump to kernel ----
    jmp 0x0000:0x7E00

disk_error:
    mov si, msg_error
    call print
hang:
    jmp hang

; --- print subroutine (same as in kernel) ---
print:
    push ax
    push si
    mov ah, 0x0E
.loop:
    lodsb
    test al, al
    jz  .done
    int 0x10
    jmp .loop
.done:
    pop si
    pop ax
    ret

KERNEL_SECTORS equ 1       ; <-- update this when kernel grows
boot_drive     db 0
msg_loading    db 'Loading AnderOS Kernel...', 13, 10, 0
msg_error      db 'Disk read error!', 13, 10, 0

times 510 - ($ - $$) db 0
dw 0xAA55