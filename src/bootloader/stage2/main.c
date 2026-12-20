#include <stdint.h>
#include "stdio.h"
#include <stdbool.h>
//#include "disk.h"
//#include "fat.h"

//"Main" function
void __attribute__((cdecl)) start(uint16_t bootDrive)
{
	clrscr();

	//User input
	//Settings
	bool spaceOnEnter = true;
	extern const uint8_t SHIFT_KEY_UK_CONVERSION_TABLE[22][2];

	struct KeyInput key;
	bool capsLockOn = false;
	bool shiftOn = false;

	while(true) {
		GetKeyboardChar(&key);
		if(key.isPressed) {
			switch (key.key) {
				case 8:		DeleteLastTerminalChar(true); 	//backspace
						break;

				case 10:	if(spaceOnEnter) putc(' '); 	//New line
						puts("\n");
						break;

				case 130:					//Left shift
				case 131:	shiftOn = true;			//Right shift
						break;

				case 134:	capsLockOn = !capsLockOn;	//Caps lock
						break;

				default:	if(shiftOn) {
							bool found = false;
							for(int i = 0; i < 22; i++){
								if(SHIFT_KEY_UK_CONVERSION_TABLE[i][0] == key.key) {
									printf("%c", SHIFT_KEY_UK_CONVERSION_TABLE[i][1]);
									found = true;
									break;
								}
							}

							if(found) break;
						}

						if((!capsLockOn && !shiftOn) && (key.key >= 'A'&& key.key <= 'Z')) printf("%c", key.key + 'a' - 'A');
						else printf("%c", key.key);
						break;
			}
		}
		else switch (key.key) {
				case 130:
				case 131:	shiftOn = false;
						break;
		}
	}
/*

	DISK floppy;
	floppy.diskID = 0;
	floppy.cylinders = 80;
	floppy.heads = 2;
	floppy.sectors = 2880;


	uint8_t outputBuffer[2048];

	bool result = DISK_OpenFile(&floppy, "long1.txt", outputBuffer);

	if(result) {
		//printf("Read successful!\n");
		puts(outputBuffer);
	}
	else printf("Read failed!");

	result = DISK_OpenFile(&floppy, "short.txt", outputBuffer);

        if(result) {
                //printf("Read successful!\n");
                puts(outputBuffer);
        }
        else printf("Read failed!\n");

	FAT_File fatFiles[NUM_FILES_TOTAL];
	FAT_File rootDir;
	char rootDirName[11] = "ROOT       ";
	for(int i  = 0; i < 11; i++) rootDir.name[i] = rootDirName[i];
	rootDirName[11] = '\0';

	uint8_t index = 0;
	bool result = FAT_GenerateFATChildren(&floppy, &rootDir, fatFiles, &index, true);
	if(!result) printf("Root dir generation failed\n");

	//printf("ROOT[3] name: %s", rootDir.children[3]->name);
	//printf("ROOT[3] isDir: %u", rootDir.children[3]->isDirectory);

	FAT_DisplayFileLayout(&rootDir, 0);

	//printf("%s", rootDir.children[3]->children[0]->name);
	result = FAT_ReadFile(&floppy, "testdir/long2.txt", outputBuffer);
	//result = FAT_ReadFile(&floppy, "LONG1   TXT", outputBuffer);

	if(result) {
                //printf("Read successful!");
                puts(outputBuffer);
        }
        else printf("Read failed!");

	for(;;);

*/
}
