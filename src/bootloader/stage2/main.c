#include "stdint.h"
#include "stdio.h"

#define _cdecl __cdecl

//"Main" function
void _cdecl cstart_(uint16_t bootDrive)
{
	//puts("Hello World From Stage 2 w/ C!");
	printf("Hello World From C w/ printf %% %s %c %d", "abc", 'D', 563);
	printf("Line 2!");
	for(;;);
}
