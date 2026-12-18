#include <stddef.h>

char *strncpy(char *dst, const char *src, size_t n)
{
    char *d = dst;
    while (n) {
        *d++ = *src;
        if (*src) src++;
        n--;
    }
    return dst;
}