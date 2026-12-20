#include <string.h>

void *memccpy(void *dst, const void *src, int c, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;
    unsigned char uc = (unsigned char)c;

    while (n--) {
       *d = *s;
       if (*d == uc) return d+1;
       d++; s++;
    }
    return NULL;
}