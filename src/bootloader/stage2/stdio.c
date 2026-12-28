#include <stdint.h>
#include "stdio.h"
#include <stdarg.h>
#include <stdbool.h>
#include "x86.h"
#include "stdio-conversiontable.h"

#define bufferSize 256

//Setup - for future
struct FILE {

};

FILE* stdin;

//Settings
const unsigned TAB_SIZE = 4;

const uint8_t DEFAULT_COLOUR = 0x0A;
const unsigned SCREEN_WIDTH = 80;
const unsigned SCREEN_HEIGHT = 25;

//Rendering
uint8_t* g_ScreenBuffer = (uint8_t*)0xB8000;
int g_ScreenX = 0, g_ScreenY = 0;
bool g_SetScanCode = false;

extern const unsigned char SCAN_CODE_1_ASCII_CONVERSION_TABLE_QWERTY[0x59];

void setcursor(int x, int y) {
        int pos = y * SCREEN_WIDTH + x;

        x86_outb(0x3D4, 0x0F);
        x86_outb(0x3D5, (uint8_t)(pos & 0xFF));

        x86_outb(0x3D4, 0x0E);
        x86_outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

unsigned char getchr(int x, int y) {
	return g_ScreenBuffer[2 * (y * SCREEN_WIDTH + x)];
}

uint8_t getcolour(int x, int y) {
	return g_ScreenBuffer[2 * (y * SCREEN_WIDTH + x) + 1];
}

void putchr(int x, int y, unsigned char c) {
	g_ScreenBuffer[2 * (y * SCREEN_WIDTH + x)] = c;
}

void putcolour(int x, int y, uint8_t colour) {
	g_ScreenBuffer[2 * (y * SCREEN_WIDTH + x) + 1] = colour;
}

void scrollback(int lines) {
	for(int y = lines; y < SCREEN_HEIGHT; y++) {
		for(int x = 0; x < SCREEN_WIDTH; x++) {
			char chr = getchr(x, y);
			uint8_t col = getcolour(x, y);

			putchr(x, y - lines, chr);
			putcolour(x, y - lines, col);
		}
	}

	for (int y = SCREEN_HEIGHT - lines; y < SCREEN_HEIGHT; y++)
        for (int x = 0; x < SCREEN_WIDTH; x++)
        {
        	putchr(x, y, '\0');
            	putcolour(x, y, DEFAULT_COLOUR);
        }

    	g_ScreenY -= lines;
}

void putc(char c) {
	switch (c) {
	case '\n':
		g_ScreenX = 0;
		g_ScreenY ++;
		break;

	case '\r':
		g_ScreenX = 0;
		break;

	case '\t':
		for(int i = 0; i < TAB_SIZE - (g_ScreenX % TAB_SIZE); i++) {
			if(i == 0) putc(' ');
			else putc('\0');
		}
		break;

	default:
		putchr(g_ScreenX, g_ScreenY, c);
		g_ScreenX++;
		break;
	}

	if(g_ScreenX >= SCREEN_WIDTH) {
		g_ScreenY++;
		g_ScreenX = 0;
	}

	if(g_ScreenY >= SCREEN_HEIGHT) scrollback(1);

	setcursor(g_ScreenX, g_ScreenY);
}

void puts(const char* str) {
	while(*str)
	{
		//if(*str == '\0') return;
		putc(*str);
		str++;
	}
}

void SignedIntegerToString(char *writeBuffer, int32_t integer)
{
	int32_t intCopy = integer;
	int tempIndex = 0;
	int writeIndex = 0;
	int remainder = 0;
	int isNegative = integer < 0;
	char tempBuffer[bufferSize];
	int i = 0;
	uint32_t length = 0;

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

		writeBuffer[writeIndex + length] = '\0';
	}
}

void UnsignedIntegerToString(char *writeBuffer, uint32_t integer)
{
        uint32_t intCopy = integer;
        int tempIndex = 0;
        int writeIndex = 0;
        uint32_t remainder = 0;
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

		writeBuffer[writeIndex + length] = '\0';
        }
}

void printf(const char* fmt, ...)
{
	va_list args;
	va_start(args, fmt);

	char buffer = '0';
	char writeBuffer[bufferSize];

	while (*fmt)
	{
		//Nanobyte uses a state machine here, but I dont want to. I want to do this with if statements.
		//I accept why he uses a state machine, but I feel like its overkill here
		//The below code is written without nanobytes statemachine implemenation, but using his explanation of different flags
		//The idea of a switch statement was taken from nanobyte

		if(*fmt != '%' && *fmt != '\\') putc(*fmt);
		else {

			if(*fmt == '%') {
			//At this point we have to deal with formatting
				fmt++;
				switch (*fmt) {
					case '%' : 	putc(*fmt);
							break;

					case 's' : 	puts(va_arg(args, const char*));
							break;

					case 'c' :	putc((char)va_arg(args, int));
							break;

					case 'd' :	int argS = va_arg(args, int);
							SignedIntegerToString(writeBuffer, (int32_t)argS);
							puts(writeBuffer);
							break;

					case 'u' :      unsigned int argU = va_arg(args, unsigned int);
							UnsignedIntegerToString(writeBuffer, (uint32_t)argU);
                                                	puts(writeBuffer);
                                                	break;

					default :	printf("%%%c is undefined", *fmt);
							break;
				}
			}

			else {
				fmt++;
				switch(*fmt) {
					case '\\' :	putc('\\');
							break;

					case '\'' :	putc('\'');
							break;

					case '\"' :	putc('\"');
							break;

					case 'n' :	putc('\n');
							putc('\r');
							break;

					case 'r' :	putc('\r');
							break;

					case 'v' :	putc('\n');
							break;

					case '?' :	putc('?');
							break;

					default :	printf("\\%c is undefined", *fmt);
							break;
				}
			}
		}
		fmt++;
	}

	va_end(args);
}

void clrscr() {
        for(int y = 0; y < SCREEN_HEIGHT; y++) {
                for(int x = 0; x < SCREEN_WIDTH; x++) {
                        putchr(x, y, '\0');
                        putcolour(x, y, DEFAULT_COLOUR);
                }
        }

        g_ScreenX = 0;
        g_ScreenY = 0;
        setcursor(0, 0);
}

bool GetKeyboardChar(struct KeyInput* out) {

	while((x86_inb(0x64) & 0x01) == 0); //Waiting to get data
	uint8_t read = x86_inb(0x60);

	if(read > 0x80) {
		read -= 0x80;
		out->isPressed = false;
	}
	else out->isPressed = true;

	out->key = SCAN_CODE_1_ASCII_CONVERSION_TABLE_QWERTY[read];

	return true;
}

void DeleteLastTerminalChar(bool allowLineJump) {
	if(g_ScreenX == 0 && g_ScreenY == 0) return;

	unsigned int previousX = g_ScreenX, previousY = g_ScreenY;

	while(getchr(previousX, previousY) == '\0') {
	if(previousX == 0) {
		if(!allowLineJump) return;

		previousX = SCREEN_WIDTH - 1;
		previousY --;
	}
	else previousX--;
	}

	putchr(previousX, previousY, '\0');
	putcolour(previousX, previousY, DEFAULT_COLOUR);

	setcursor(previousX, previousY);
	g_ScreenX = previousX;
	g_ScreenY = previousY;
}
