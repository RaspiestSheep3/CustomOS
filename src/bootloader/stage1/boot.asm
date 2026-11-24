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


	;Current mission:
	;	1. Read the root directory to find where main.asm is
	;	2. Read the FAT table to find out which clusters it exists at
	;	3. Read those clusters off FAT
	;	4. Somehow run those clusters to run main.asm

	;Step 1 - We need to get the root directory into memory
	mov [ebr_drive_number], dl
	mov ax, 19	;Root directory start sector
	mov cl, 1	;Reading 1 sector
	mov bx, 0x7E00	;Putting the data after the bootloader in memory

	call disk_read

	;Step 2 - Reading the root directory to find kernel.bin
	;0x7E00 is the first memory address of the root directory
	mov bx, 0x7E00
	mov si, kernelFileName;

	call FindRootDirectoryFile

	;Saving the starting cluster into dx
	push ax

	;Step 3 - Loading the FAT table into memory
        mov ax, 1       	;FAT Table start sector
        mov cl, 9       	;Reading 9 sectors because thats how big a single FAT table is
        mov bx, FAT_BUFFER  	;I'm giving the root directory exactly how much space it needs
	mov dl, [ebr_drive_number]

	call disk_read

	pop ax

	;Step 4 -reading the FAT table + loading it into memory
	push ax

	mov ax, MAIN_START_POINT
	mov es, ax

	pop ax
	push ax

	xor bx, bx
	mov cx, 0
	;mov bx, MAIN_START_POINT
	call LoadFromFATIntoMemory

;Parameters:
;	PUSH AX BEFORE CALLING, no need to manually pop after
;	ax - The starting cluster
;	bx - The memory offset for where we put it
;	cx - BX Offest
LoadFromFATIntoMemory:
	push bx
	push cx
	push dx

	;Offset calculation - ax becomes the FAT offset
	mov dx, ax
	shr ax, 1
	add ax, dx

	;Loading into memory
	push ax
	push cx
	push dx
	push bx

	add bx, cx
	mov cl, 1
	mov ax, dx
	mov dl, [ebr_drive_number]
	add ax, LBA_CLUSTER_CONVERSION

	call disk_read

	pop bx
	pop dx
	pop cx
	pop ax

	;Reading the FAT table for the next cluster
	mov bx, FAT_BUFFER
	add bx, ax
	mov ax, [bx]
	;We have to do some black magic because each entry is 1.5B
	and dx, 1
	cmp dx, 0

	je .AXEven
	jmp .AXOdd

.AXEven:
	and ax, 0x0FFF
	jmp .AfterAXShifts

.AXOdd:
	mov si, testFlag2
	call puts

	shr ax, 4
	jmp .AfterAXShifts

.AfterAXShifts:
	mov si, testFlag1
	call puts

	cmp ax, 0xFF8
	jge .done

	;If this triggers, we need to move to the new location

	pop dx
	pop cx
	pop bx

	mov bx, FAT_BUFFER
	add bx, ax
	add cx, 512

	mov si, testFlag4
	call puts

	jmp LoadFromFATIntoMemory

.done:
	pop ax

	;Step 5- jumping to main
	mov si, loadingMessage
	call puts

	mov dl, [ebr_drive_number]
	mov ax, MAIN_START_POINT
	mov es, ax
	xor bx, bx
	jmp MAIN_START_POINT:0x0000

;Parameters:
;	- bx - Pointing at the root directory
;	- si - The file name we're trying to find
;Returns:
;	- ax - Starting sector number
FindRootDirectoryFile:
	push cx
	push si
	;push bx
	push ax
	push dx

	mov cx, 11 ;FAT12 is 11 characters long

.CompareLoop:
	mov al, [bx]
	mov dl, [si]

	cmp al, dl
	je .Match

	;Where we dont match, this triggers
	add bx, 32 	;An entry in FAT12 is 32 bytes long
	mov si, kernelFileName;
	mov cx, 11
	jmp .CompareLoop

.Match:
	inc si
	inc bx
	dec cx
	jz .FoundFile

	jmp .CompareLoop

.FoundFile:
	mov si, foundFile
	call puts

	pop dx
	pop ax

	;Resetting our offset
	sub bx, 11
	add bx, 0x7e00
	mov ax, [bx + 26]

	;pop bx
        pop si
        pop cx

	ret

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

;Required for FAT12
FAT_BUFFER equ 0x9A00
FAT_TABLE_SIZE equ 6144
LBA_CLUSTER_CONVERSION equ 31
MAIN_START_POINT equ 0x1000

crashMessage: db 'Read Failed', ENDL, 0
kernelFileName : db 'STAGE2  BIN'
foundFile : db 'Found', ENDL, 0
loadingMessage : db 'Loading', ENDL, 0

testFlag1 : db 'Flag 1', ENDL, 0
testFlag2 : db 'Flag 2', ENDL, 0
testFlag3 : db 'Flag 3', ENDL, 0
testFlag4 : db 'Flag 4', ENDL, 0

times 510 - ($ - $$) db 0
dw 0AA55h
