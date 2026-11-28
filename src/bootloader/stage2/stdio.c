#include "stdint.h"
#include "stdio.h"
#include "x86.h"

#define bufferSize 256

void putc(char c)
{
	x86_Video_WriteCharTeletype(c, 0);
}

void puts(const char* str)
{
	while(*str)
	{
		//if(*str == '\0') return;
		putc(*str);
		str++;
	}
}

void IntegerToString(char *writeBuffer, int16_t integer)
{
	int intCopy = integer;
	int index = 1;
	int remainder = 0;
	int isNegative = integer < 0;
	char tempBuffer[bufferSize];
	int i = 0;

	if(integer == 0)
	{
		writeBuffer[0] = '0';
		writeBuffer[1] = '\0';
	}
	else
	{
		if(isNegative) intCopy = integer * -1;
		writeBuffer[0] = '\0';

		//My plan is to write the number in revrse, then reverse it at the end
		while(intCopy > 0)
		{
			remainder = intCopy % 10;
			writeBuffer[index] = remainder + '0';
			intCopy = (intCopy - remainder) / 10;
			index++;
		}
		if(isNegative) writeBuffer[index] = '-';

		//Performing the reverse
		for(i = 0; i < bufferSize; i++) tempBuffer[i] = writeBuffer[bufferSize - i - 1];
		for(i = 0; i < bufferSize; i++) writeBuffer[i] = tempBuffer[i];
	}
}

void _cdecl printf(const char* fmt, ...)
{

	char buffer = '0';
	int* argp = (int*)&fmt;
	char writeBuffer[bufferSize];

	argp++;

	while (*fmt)
	{
		//Nanobyte uses a state machine here, but I dont want to. I want to do this with if statements.
		//I accept why he uses a state machine, but I feel like its overkill here
		//The below code is written without nanobytes statemachine implemenation, but using his explanation of different flags
		//The idea of a switch statement was taken from nanobyte

		if(*fmt != '%') putc(*fmt);
		else
		{
			//At this point we have to deal with formatting
			fmt++;
			switch (*fmt)
			{
				case '%' : 	putc(*fmt);
						break;

				case 's' : 	puts(*argp);
						argp++;
						break;

				case 'c' :	putc(*argp);
						argp++;
						break;

				case 'd' :	IntegerToString(writeBuffer, *(int16_t*)argp);
						puts(writeBuffer);
						argp++;
						break;

				case 'l' : 	break;

				case 'h' : 	break;
			}
		}
		fmt++;
	}
}
