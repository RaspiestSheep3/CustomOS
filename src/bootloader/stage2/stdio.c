#include "stdio.h"
#include <stdarg.h>
#include <stdbool.h>
#include "x86.h"
#include "stdio-conversiontable.h"

#define bufferSize 256

//File setup
FILE stdinFile = {
    .fd = 0, //0 = stdin, 1 = stdout, 2 = stderr
    .buffer = {0},
    .bufferPointer = 0
};

FILE* stdin = &stdinFile;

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
extern const uint8_t SHIFT_KEY_UK_CONVERSION_TABLE[22][2];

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

void putc(char c, uint8_t colour) {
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
			if(i == 0) putc(' ', colour);
			else putc('\0', colour);
		}
		break;

	default:
		putchr(g_ScreenX, g_ScreenY, c);
		putcolour(g_ScreenX, g_ScreenY, colour);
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
		putc(*str, DEFAULT_COLOUR);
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

uint8_t ANSIToVGA(uint8_t ANSIColour) {
	switch (ANSIColour) {
		case 0 :	return DEFAULT_COLOUR;	//Default
		case 30:	return 0x00;		//Black
		case 31:	return 0x0C;		//Red
		case 32:	return 0x0A;		//Green
		case 33:	return 0x0E;		//Yellow
		case 34:	return 0x09;		//Blue
		case 35:	return 0x0D;		//Magenta / Purple
		case 36:	return 0x0B;		//Cyan
		case 37:	return 0x0F;		//White

		default:	puts("ANSI Colour code unrecognised");
	}
}

uint16_t ANSIColourCodes(const char* fmt) {
	uint8_t fmtStepAmount = 0;

	const char ansiMarker[3] = {'3', '3', '['};

	for(int i = 0; i < 3; i++) {
		if(*fmt != ansiMarker[i]) {
			puts("Invalid ANSI code attempt\n");
			return DEFAULT_COLOUR;
		}
		fmt++;
		fmtStepAmount++;
	}

	uint8_t characterColour;
	uint8_t backgroundColour;
	uint8_t rawCharacterColour;
	uint8_t rawBackgroundColour;

	if(*(fmt + 1) == 'm' || *(fmt + 1) == ';'){
		rawCharacterColour = *fmt - '0';
		fmt++;
		fmtStepAmount++;
	}

	else {
		rawCharacterColour = (*fmt - '0') * 10 + *(fmt + 1) - '0';
		fmt += 2;
		fmtStepAmount += 2;
	}

	if(*fmt == ';') {
		if(*(fmt + 1) == 'm'){
         		rawBackgroundColour = *fmt - '0';
               		fmt++;
			fmtStepAmount++;
        	}

        	else {
                	rawBackgroundColour = (*fmt - '0') * 10 + *(fmt + 1) - '0';
                	fmt += 2;
			fmtStepAmount += 2;
        	}

		 backgroundColour = ANSIToVGA(rawBackgroundColour);
	}
	else backgroundColour = DEFAULT_COLOUR & 0xF0;

	characterColour = ANSIToVGA(rawCharacterColour);

	fmt++;
	fmtStepAmount++;

	uint8_t returnColour = (backgroundColour << 4) | characterColour;
	uint16_t output = (fmtStepAmount << 8) | returnColour;

	return output;
}

void printf(const char* fmt, ...)
{
	va_list args;
	va_start(args, fmt);

	char buffer = '0';
	char writeBuffer[bufferSize];

	uint8_t writeColour = DEFAULT_COLOUR;
	while (*fmt)
	{
		//Nanobyte uses a state machine here, but I dont want to. I want to do this with if statements.
		//I accept why he uses a state machine, but I feel like its overkill here
		//The below code is written without nanobytes statemachine implemenation, but using his explanation of different flags
		//The idea of a switch statement was taken from nanobyte

		if(*fmt != '%' && *fmt != '\\') putc(*fmt, writeColour);
		else {

			if(*fmt == '%') {
			//At this point we have to deal with formatting
				fmt++;
				switch (*fmt) {
					case '%' : 	putc(*fmt, writeColour);
							break;

					case 's' : 	puts(va_arg(args, const char*));
							break;

					case 'c' :	putc((char)va_arg(args, int), writeColour);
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
					case '\\' :	putc('\\', writeColour);
							break;

					case '\'' :	putc('\'', writeColour);
							break;

					case '\"' :	putc('\"', writeColour);
							break;

					case 'n' :	putc('\n', writeColour);
							putc('\r', writeColour);
							break;

					case 'r' :	putc('\r', writeColour);
							break;

					case 'v' :	putc('\n', writeColour);
							break;

					case '?' :	putc('?', writeColour);
							break;

					case '0' :	fmt++;
							//printf("ANSI Processing\n");
							uint16_t ansiReturn = ANSIColourCodes(fmt);
							writeColour = ansiReturn & 0xFF;
							fmt += (ansiReturn >> 8) & 0xFF;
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

//Note - fgets reads n-1 characters
char* fgets(char *str, int n, FILE *stream) {
	unsigned int writePointer = 0;

	for(int i = 0; i < n; i++) str[i] = 0;

	//stdin - we can handle this seperately
	if(stream->fd == 0) {
		bool spaceOnEnter = false;

		struct KeyInput key;
		bool capsLockOn = false;
		bool shiftOn = false;
		bool enterPressed = false;

		while((writePointer < n - 1) && (!enterPressed)) {
			GetKeyboardChar(&key);
			if(key.isPressed) {
				switch (key.key) {
					case 8:		DeleteLastTerminalChar(true); 	//backspace
							break;

					/* Keeping for future stuff, not needed here
					case 10:	if(spaceOnEnter) putc(' '); 	//New line
							puts("\n");
							break; */

					case 10:	puts("\n");			//New line
							str[writePointer++] = '\n';
							str[writePointer++] = '\0';
							enterPressed = true;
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
										str[writePointer++] = SHIFT_KEY_UK_CONVERSION_TABLE[i][1];
										found = true;
										break;
									}
								}

								if(found) break;
							}

							if((!capsLockOn && !shiftOn) && (key.key >= 'A'&& key.key <= 'Z')) {
								printf("%c", key.key + 'a' - 'A');
								str[writePointer++] = key.key + 'a' - 'A';
							}
							else {
								printf("%c", key.key);
								str[writePointer++] = key.key;
							}
							break;
				}
			}
			else switch (key.key) {
				case 130:
				case 131:	shiftOn = false;
						break;
			}
		}
	}
	else {
		//TODO Standard file handling
	}

	return str;
}
