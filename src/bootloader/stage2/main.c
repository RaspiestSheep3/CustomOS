#include "stdint.h"
#include "stdio.h"

//"Main" function
void _cdecl cstart_(uint16_t bootDrive)
{
	puts("testing");
	//printf("Hello 2!");
	printf("Hello World From C w/ printf %% %s %c", "abc", 'D');
	//puts("Hello World From Stage 2 w/ C!\n");
	//puts("Test");
	for(;;);
}
