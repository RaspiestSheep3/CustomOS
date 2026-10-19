org 0x7C00	;Required to make system work properly
bits 16

%define ENDL 0x0D, 0x0A

;Adding some stuff needed so the FAT file system doesnt complain

jmp short start
nop

bdb_oem:			db 'MSWIN4.1'
bdb_bytes_per_sector: 		dw 512
bdb_sectors_per_cluster: 	db 1
bdb_reserved_sectors: 		dw 1
bdb_fat_count:			db 2
bdb_dir_entries_count:		dw 0E0h
bdb_total_sectors:		dw 2880
bdb_media_descriptor_type:	db 0F0h
bdb_sector_per_fat:		dw 9
bdb_sectors_per_track:		dw 18
bdb_heads:			dw 2
bdb_hidden_sectors:		dd 0
bdb_large_sector_count:		dd 0

;Extended boot record
ebr_drive_number:		db 0
				db 0 			;Reserved byte
ebr_signature:			db 29h
ebr_volume_id:			db 12h, 34h, 56h, 78h 	;Random numbers, just need 4 bytes
ebr_volume_label:		db 'MONGREL OS '	;11 byte string
ebr_system_id: 			db 'FAT12   '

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

	mov [ebr_drive_number], dl
	mov ax, 1	;LBA = 1, second sector from disk
	mov cl, 1
	mov bx, 0x7E00	;Data after the bootloader

	call disk_read


    	mov si, greeting
    	call puts

   	cli
	hlt

floppy_error:
	mov si, crashMessage
	call puts
	jmp wait_key_and_reboot

wait_key_and_reboot:
	mov ah, 0
	int 16h

	jmp 0FFFFh:0 	;Jump to beginning of bios

.halt:
    	cli
	hlt

;Converting an LBA address into a CHS address
;Parameters:
;	- ax : LBA address
;Returns:
;	- cx [bits 0-5] : sector number
;	- cx[bits 6-15] : cylinder
;	- dh 		: header
lba_to_chs:
	push ax
	push dx

	xor dx, dx ;dx = 0
	div word[bdb_sectors_per_track]	; ax = LBA / SectorsPerTrack
					; dx = LBA % SectorsPerTrack
	inc dx				; dx = (LBA % SectorsPerTrack + 1) = sector
	mov cx, dx			; cx = sector

	xor dx, dx			; dx = 0
	div word [bdb_heads]	 	; ax = (LBA / SectorsPerTrack) / Heads = cylinder
					; dx = (LBA / SectorsPerTrack) % Heads = head

	mov dh, dl			; dl = head
	mov ch, al			; ch = cylinder
	shl ah, 6
	or cl, ah			; put upper 2 bits of cylinder in cl

	pop ax
	mov dl, al			; restoring DL
	pop ax
	ret

;Read sectors from disk
; Parameters:
;	- ax : LBA address
;	- cl : number of sectors to read (up to 128)
;	- dl : drive number
;	- es:bx : memory address for data storage

disk_read:
	push ax
	push bx
	push cx
	push dx
	push di

	push cx
	call lba_to_chs
	pop ax	;al : number of sectors to read

	mov ah, 02h
	mov di, 3	;We have to try thrice because IRL floppy disks suck

.retry:
	pusha 		;Saving all registers
	stc		;Manually setting carry flag
	int 13h		;Carry flag cleared => operation succeeded, else failed
	jnc .done

	;Read failed
	popa
	call disk_reset

	dec di
	test di, di
	jnz .retry

.fail:
	;If we exit the loop all operations failed
	jmp floppy_error

.done:
	popa

	pop di
	pop dx
	pop cx
	pop bx
	pop ax
	ret

disk_reset:
	pusha
	mov ah, 0
	stc
	int 13h
	jc floppy_error
	popa
	ret

greeting: db 'Hello World', ENDL, 'Line 3', ENDL, 0
crashMessage: db 'Floppy Read Failed', ENDL, 'Stopping Boot Sequence', ENDL, 0

times 510 - ($ - $$) db 0
dw 0AA55h
