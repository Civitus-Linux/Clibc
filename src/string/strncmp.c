#include <stddef.h>

int strncmp(const char *a, const char *b, size_t n)
{
    size_t i=0;
    while (i < n && *a && *a == *b) a++, b++, i++;
    if (i == n) return 0;
    return (unsigned char)*a - (unsigned char)*b;
}