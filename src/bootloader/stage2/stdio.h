#pragma once
#include <stdbool.h>

struct KeyInput{
        uint8_t key;
        bool isPressed; //True = pressed trigger, false = release trigger
};

void putc(char c);
void puts(const char* str);
void printf(const char* fmt, ...);
void clrscr();
bool GetKeyboardChar(struct KeyInput* out);
void DeleteLastTerminalChar(bool allowLineJump);
