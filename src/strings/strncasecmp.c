#include <strings.h>
#include <stddef.h>
#include <ctype.h>

int strncasecmp(const char *a, const char *b, size_t n)
{
    while (n-- && tolower((unsigned char)*a) == tolower((unsigned char)*b))
        if (!*a++) return 0;
        else b++;

    return n == (size_t)-1 ? 0 : tolower((unsigned char)*a) - tolower((unsigned char)*b);
}