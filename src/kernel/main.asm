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

    push cs
    pop ds
    push cs
    pop es

    mov ax, cs
    mov ss, ax
    mov sp, 0xFFFE          ; Safe stack pointer

    mov si, greeting
    call puts

    hlt

.halt:
    jmp .halt

greeting: db ".88b  d88.  .d88b.  d8b   db  d888b  d8888b. d88888b db         .d88b.  .d8888.", ENDL, "88'YbdP`88 .8P  Y8. 888o  88 88' Y8b 88  `8D 88'     88        .8P  Y8. 88'  YP", ENDL, "88  88  88 88    88 88V8o 88 88      88oobY' 88ooooo 88        88    88 `8bo.", ENDL, "88  88  88 88    88 88 V8o88 88  ooo 88`8b   88~~~~~ 88        88    88   `Y8b.", ENDL, "88  88  88 `8b  d8' 88  V888 88. ~8~ 88 `88. 88.     88booo.   `8b  d8' db   8D", ENDL, "YP  YP  YP  `Y88P'  VP   V8P  Y888P  88   YD Y88888P Y88888P    `Y88P'  `8888Y'", ENDL, 0
