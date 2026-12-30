#include <stdint.h>
#include "stdio.h"
#include <stdbool.h>
//#include "disk.h"
//#include "fat.h"

//"Main" function
void __attribute__((cdecl)) start(uint16_t bootDrive)
{
	clrscr();
	char readBuffer[4096] = {0};
	while(true) {
		//printf("\p");
		printf("\\033[33m~>\\033[0m");
		fgets(readBuffer, 100, stdin);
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
