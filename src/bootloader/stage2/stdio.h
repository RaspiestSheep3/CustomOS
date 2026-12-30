#pragma once
#include <stdbool.h>
#include <stdint.h>

struct KeyInput{
        uint8_t key;
        bool isPressed; //True = pressed trigger, false = release trigger
};

//File setup
#define BUFSIZ 8192

typedef struct FILE {
        int fd;
	char buffer[BUFSIZ];
	unsigned int bufferPointer;
} FILE;

extern FILE* stdin;

void putc(char c, uint8_t colour);
void puts(const char* str);
void printf(const char* fmt, ...);
void clrscr();
bool GetKeyboardChar(struct KeyInput* out);
void DeleteLastTerminalChar(bool allowLineJump);
char* fgets(char *str, int n, FILE *stream);
