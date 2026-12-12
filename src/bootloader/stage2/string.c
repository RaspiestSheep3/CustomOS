#include "string.h"
#include "stdint.h"

const char* strchr(const char* str, char chr) {
	if(str == NULL) return NULL;

	while (*str) {
		if(*str == chr) return str;
		++str;
	}

	return NULL;
}

char* strcpy(char* dst, const char* src) {
	char* origDst = dst;

	if(dst == NULL) return NULL;

	if(src == NULL) {
		*dst = '\0';
		return dst;
	}

	while(*src) {
		*dst = *src;
		++src;
		++dst;
	}

	*dst = '\0';
	return origDst;
}

unsigned strlen(const char* str) {
	unsigned len = 0;

	while(*str) {
		++len;
		++str;
	}

	return len;
}

int strcmp(const char* str1, const char* str2) { //https://stackoverflow.com/questions/36518931/what-does-strcmp-return-if-two-similar-strings-are-of-different-lengths
	for ( ; *str1 == *str2; str1++, str2++)
    	if (*str1 == '\0')
       		return 0;
    	return ((*(unsigned char *)str1 < *(unsigned char *)str2) ? -1 : +1);
}
