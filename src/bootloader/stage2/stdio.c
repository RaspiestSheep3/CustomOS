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
		if(*str == '\n') putc('\r');
		str++;
	}
}

void SignedIntegerToString(char *writeBuffer, int16_t integer)
{
	int intCopy = integer;
	int tempIndex = 0;
	int writeIndex = 0;
	int remainder = 0;
	int isNegative = integer < 0;
	char tempBuffer[bufferSize];
	int i = 0;
	int length = 0;

	if(integer == 0)
	{
		writeBuffer[0] = '0';
		writeBuffer[1] = '\0';
	}
	else
	{
		if(isNegative) intCopy = integer * -1;

		//My plan is to write the number in revrse, then reverse it at the end
		while(intCopy > 0)
		{
			remainder = intCopy % 10;
			//puts("\nRemainder : ");
			//putc(remainder + '0');
			tempBuffer[tempIndex] = remainder + '0';
			intCopy = (intCopy - remainder) / 10;
			tempIndex++;
		}

		length = tempIndex;

		if(isNegative){
			writeBuffer[writeIndex] = '-';
			writeIndex++;
		}

		for(i = 0; i < length; i++){
			writeBuffer[writeIndex + i] = tempBuffer[length - i - 1];
		}
	}
}

void UnsignedIntegerToString(char *writeBuffer, uint16_t integer)
{
        int intCopy = integer;
        int tempIndex = 0;
        int writeIndex = 0;
        int remainder = 0;
        char tempBuffer[bufferSize];
        int i = 0;
        int length = 0;

        if(integer == 0)
        {
                writeBuffer[0] = '0';
                writeBuffer[1] = '\0';
        }
        else
        {
                //My plan is to write the number in revrse, then reverse it at the end
                while(intCopy > 0)
                {
                        remainder = intCopy % 10;
                        //puts("\nRemainder : ");
                        //putc(remainder + '0');
                        tempBuffer[tempIndex] = remainder + '0';
                        intCopy = (intCopy - remainder) / 10;
                        tempIndex++;
                }

                length = tempIndex;

                for(i = 0; i < length; i++){
                        writeBuffer[writeIndex + i] = tempBuffer[length - i - 1];
                }
        }
}

void printf(const char* fmt, ...)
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

				case 'd' :	SignedIntegerToString(writeBuffer, *(int16_t*)argp);
						puts(writeBuffer);
						argp++;
						break;

				case 'u' :      UnsignedIntegerToString(writeBuffer, *(uint16_t*)argp);
                                                puts(writeBuffer);
                                                argp++;
                                                break;
			}
		}
		fmt++;
	}

	//Moving the cursor to the next line
	puts("\n");
}
