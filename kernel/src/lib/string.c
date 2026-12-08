#include "lib/string.h"

size_t strlen(const char *s) {
    size_t n = 0;
    while (s[n]) n++;
    return n;
}

int strcmp(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return (unsigned char)*a - (unsigned char)*b;
}

int strncmp(const char *a, const char *b, size_t n) {
    for (; n > 0; n--, a++, b++) {
        if (*a != *b || *a == '\0')
            return (unsigned char)*a - (unsigned char)*b;
    }
    return 0;
}

char *strcpy(char *dst, const char *src) {
    char *d = dst;
    while ((*d++ = *src++))
        ;
    return dst;
}

// Turns a number into text, like 255 -> "255" (base 10) or "ff" (base 16).
// buf needs room for 65 chars (64 binary digits + '\0').
char *utoa(uint64_t value, char *buf, int base) {
    const char *digits = "0123456789abcdef";
    char tmp[65];
    int i = 0;
    do {
        tmp[i++] = digits[value % base];
        value /= base;
    } while (value > 0);
    int j = 0;
    while (i > 0) buf[j++] = tmp[--i];  // digits come out backwards, so flip them
    buf[j] = '\0';
    return buf;
}
