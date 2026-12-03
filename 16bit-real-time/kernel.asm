[BITS 16]
[ORG 0x7E00]           ; <-- IMPORTANT: not 0x7C00

kernel_start:
    xor ax, ax
    mov ds, ax          ; reestablish segments (don't trust bootloader)
    mov es, ax

    mov ah, 0x00        ; clear screen
    mov al, 0x03
    int 0x10

    mov si, message
    call print
    mov si, message2
    call print
    mov si, message3
    call print

    jmp shell_loop


shell_loop:
    ; get the string ready
    mov si, prompt
    ; print prompt
    call print

    ;read the line
    call read_line

    ; Commands:

    ; Check for cmd "hello"
    mov si, buffer
    mov di, cmd_hello       ; di points to the command string
    call cmpstr
    je  .do_hello

    ; Check for cmd "cls"
    mov si, buffer
    mov di, cmd_cls
    call cmpstr
    je  .do_cls

    ; Check for cmd "reboot"
    mov si, buffer
    mov di, cmd_reboot
    call cmpstr
    je  .do_reboot

    ; Check for cmd "about"
    mov si, buffer
    mov di, cmd_about       ; di points to the command string
    call cmpstr
    je  .do_about


    ; if no commands match
    mov si, msg_unknown
    call print
    jmp shell_loop

    ; End of commands



    mov si, buffer
    call print

    mov si, newline
    call print

    jmp shell_loop

.do_hello:
    mov si, msg_hello
    call print
    jmp shell_loop

.do_cls:
    mov ah, 0x00
    mov al, 0x03
    int 0x10
    jmp shell_loop

.do_reboot:
    mov si, msg_reboot
    call print
    jmp 0xFFFF:0x0000

.do_about:
    mov si, msg_about
    call print
    jmp shell_loop


hang:
    jmp hang

;--------------------
;       Utils:
;____________________

; Compare string function:

cmpstr:
.loop:
    mov al, [si]
    cmp al, [di]

    jne .mismatch

    test al, al
    jz .match

    inc si
    inc di

    jmp .loop

.match:
    ret

.mismatch:
    mov al, 1
    cmp al, 0
    ret


; Print function:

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

; Read_line function

read_line:
    mov di, buffer
.loop:
    xor ah, ah      ; AH = 0
    int 0x16

    cmp al, 13          ; Did they press Enter?
    je  .done           ; If yes, we are finished reading.

    ; If we get here, they typed a normal letter. Let's save it.
    mov [di], al        ; Put the character (AL) into memory at [DI]
    inc di              ; Move DI forward by 1 byte

    ; Now let's echo it to the screen so they can see what they typed
    mov ah, 0x0E        ; Teletype output
    int 0x10            ; (AL already contains the character!)

    jmp .loop
.done:
    mov byte [di], 0
    ; Print a newline, so the cursor drops to the next line...
    mov ah, 0x0e
    mov al, 13
    int 0x10
    mov al, 10
    int 0x10

    ret


message db 'AnderOS kernel loaded and running!', 0Dh, 0Ah, 0
message2 db 'Press Ctrl+Alt+x to quit.', 0Dh, 0Ah, 0
message3 db 'Welcome to the Shell!', 0Dh, 0Ah, 0


prompt   db '> ', 0
echo_msg db 'You typed: ', 0
buffer   times 64 db 0   

newline db 0Dh, 0Ah, 0   

cmd_hello   db 'hello', 0
cmd_cls     db 'cls', 0
cmd_reboot    db 'reboot', 0
cmd_about   db 'about', 0


msg_hello   db 'Hello to you too!', 0Dh, 0Ah, 0
msg_reboot db 'Rebooting...', 0Dh, 0Ah, 0
msg_about   db 'Made by Austin ADev, AnderDOS (AnderOS)', 0Dh, 0Ah, 0


msg_unknown db 'Unknown command.', 0Dh, 0Ah, 0

; Pad kernel to a whole number of sectors so the bootloader can read exactly
; however many sectors this file becomes. (Optional but tidy.)
; times (512 - ($ - $$) % 512) % 512 db 0