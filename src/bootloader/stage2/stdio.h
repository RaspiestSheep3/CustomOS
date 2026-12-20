#pragma once
#include <stdbool.h>

struct KeyInput{
        char key;
        bool isPressed; //True = pressed trigger, false = release trigger
};

void putc(char c);
void puts(const char* str);
void printf(const char* fmt, ...);
void clrscr();
bool getkeyboardchar(struct KeyInput* out);
