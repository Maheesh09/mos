#ifndef MOS_STRING_H
#define MOS_STRING_H
#include <stddef.h>
#include <stdint.h>

size_t strlen(const char *s);
int    strcmp(const char *a, const char *b);
int    strncmp(const char *a, const char *b, size_t n);
char  *strcpy(char *dst, const char *src);
char  *utoa(uint64_t value, char *buf, int base);

void *memset(void *s, int c, size_t n);
void *memmove(void *dst, const void *src, size_t n);

#endif
