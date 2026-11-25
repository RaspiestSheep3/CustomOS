bits 16

section _ENTRY class=CODE

extern _cstart_
global entry

entry:
	;cli
	;mov ax, ds
	;mov ss, ax
	;mov sp, 0
	;mov bp, sp
	;sti

	cli
    	mov ax, cs
    	mov ds, ax
    	mov es, ax
    	mov ss, ax
    	mov sp, 0xFFFE
    	sti

	;boot drive should be in dl, send it as argument to main function
	xor dh, dh
	push dx
	call _cstart_

	;Safety check if we ever exit _cstart_
	cli
	hlt
