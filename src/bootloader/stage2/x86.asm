bits 16

;Not startup -> TEXT not ENTRY
section _TEXT class=CODE

;
; int 10h ah=0Eh
; args: character, page
;

global _x86_Video_WriteCharTeletype
_x86_Video_WriteCharTeletype:
	;cdecl convention
	push bp
	mov bp, sp

	;Saving bx
	push bx

	mov ah, 0Eh
	mov al, [bp + 4]
	mov bh, [bp + 6]

	int 10h

	pop bx

	;cdecl conventoin
	mov sp, bp
	pop bp
	ret
