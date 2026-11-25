#include "stdint.h"
#include "stdio.h"

//"Main" function
void _cdecl cstart_(uint16_t bootDrive)
{
	puts("Hello World From Stage 2 w/ C!");
	for(;;);
}
