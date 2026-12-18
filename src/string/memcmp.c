#include <stddef.h>

int memcmp(const void *a, const void *b, size_t n)
{
    const unsigned char *p = a;
    const unsigned char *q = b;

    while (n && *p == *q) {
        p++;
        q++;
        n--;
    }
    return n ? (int)*p - (int)*q : 0;
}