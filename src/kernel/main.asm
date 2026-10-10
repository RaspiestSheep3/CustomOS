[org 0x7c00] ;Required to make system work properly
bits 16

%define ENDL 0x0D, 0x0A

start:
    jmp main

;Prints to string
puts:
    ; saving the restiers I intend to modify
    push si
    push ax

.loop:
    lodsb
    or al, al ;Checks if the next character is blank
    jz .done
    
    mov ah, 0x0e
    mov bh, 0
    int 0x10

    jmp .loop

.done:
    pop ax
    pop si
    ret

main:

    mov ax, 0
    mov ds, ax
    mov es, ax

    ;setting up the stack
    mov ss, ax
    mov sp, 0x7c00 ;Stack moves downwards

    mov si, greeting
    call puts

    hlt

.halt:
    jmp .halt

greeting: db 'Hello From Main', ENDL, 'Line 2', ENDL, 0

times 510 - ($ - $$) db 0
dw 0AA55h
