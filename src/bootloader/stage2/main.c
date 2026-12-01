#include "stdint.h"
#include "stdio.h"
#include "disk.h"

#define _cdecl __cdecl

//"Main" function
void _cdecl cstart_(uint16_t bootDrive)
{
	//puts("Hello World From Stage 2 w/ C!");
	//printf("Hello World From C w/ printf %% %s %c %d", "abc", 'D', 563);
	//printf("Line 2!");

	DISK floppy;
	floppy.diskID = 0;
	floppy.cylinders = 80;
	floppy.heads = 2;
	floppy.sectors = 2880;

	uint8_t outputBuffer[2048];
	bool result = DISK_OpenFile(&floppy, "long1.txt", outputBuffer);

	if(result) {
		//printf("Read successful!");
		puts(outputBuffer);
	}
	else printf("Read failed!");

	result = DISK_OpenFile(&floppy, "short.txt", outputBuffer);

        if(result) {
                //printf("Read successful!");
                puts(outputBuffer);
        }
        else printf("Read failed!");

	for(;;);
}
