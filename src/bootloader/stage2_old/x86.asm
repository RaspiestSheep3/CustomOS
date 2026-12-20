bits 16

;Not startup -> TEXT not ENTRY
section _TEXT class=CODE

;
; int 10h ah=0Eh
; args: character, page
;

;32 bit integer division
;See Open Watcom or https://www.youtube.com/watch?v=7CrUM8Uf9ho&list=PLFjM7v6KGMpiH2G-kT781ByCNC_0pKpPN&index=8 12:13
global __U4D
__U4D:
	shl edx, 16
	mov dx, ax
	mov eax, edx
	xor edx, edx

	shl ecx, 16
	mov cx, bx

	div ecx
	mov ebx, edx
	mov ecx, edx
	shr ecx, 16

	mov edx, eax
	shr edx, 16

	ret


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

global _x86_Disk_Reset
_x86_Disk_Reset:
	push bp
        mov bp, sp

	mov ah, 0
	mov dl, [bp + 4] ;First argument
	stc
	int 13h

	mov ax, 1
	sbb ax, 0	;1 = success, 0 = fail

	mov sp, bp
        pop bp
        ret

global _x86_Disk_Read
_x86_Disk_Read:
        push bp
        mov bp, sp

	push bx
	push es

        mov dl, [bp + 4] ;First argument - drive
        mov ch, [bp + 6] ;cylinder lower
	mov cl, [bp + 7] ;cylinder upper
	shl cl, 6

	mov dh, [bp + 8] ;head

	mov al, [bp + 10]
	and al, 3Fh
	or cl ,al

	mov al, [bp + 12]

	mov bx, [bp + 16]
	mov es, bx
	mov bx, [bp + 14]


	mov ah, 02h

	stc
        int 13h

        mov ax, 1
        sbb ax, 0       ;1 = success, 0 = fail

	pop es
	pop bx

        mov sp, bp
        pop bp
        ret

global _x86_Disk_GetDriveParams
_x86_Disk_GetDriveParams:
	push bp
        mov bp, sp

	push si
	push bx
	push es
	push di

	mov dl, [bp + 4]
	mov ah, 08h
	mov di, 0
	mov es, di

	stc
	int 13h

	mov ax, 1
	sbb ax, 0 ;1 = success, 0 = fail

	;Returning data with pointers
	mov si, [bp + 6]
	mov [si], bl

	mov bl, ch
	mov bh, cl
	shr bh, 6
	mov si, [bp + 8]
	mov [si], bx

	xor ch, ch
	and cl, 3Fh
	mov si, [bp + 10]
	mov [si], cx

	mov cl, dh
	mov si, [bp + 12]
	mov [si], cx

	pop di
	pop es
	pop bx
	pop si

	mov sp, bp
        pop bp
        ret
