#include <string.h>

char *strncat(char *dst, const char *src, size_t n)
{
    char *d = dst;
    size_t i = 0;

    while (*d) d++;
    while (i < n && src[i] != '\0')
    {
        d[i] = src[i];
        i++;
    }
    d[i] = '\0';
    return dst;
}