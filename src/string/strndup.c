#include <string.h>
#include <stdlib.h>

char *strndup(const char *s, size_t n)
{
    size_t len = 0;
    char *dup;

    while (len < n && s[len] != '\0') len++;

    dup = malloc(len + 1);
    if (dup == NULL) return NULL;

    memcpy(dup, s, len);
    dup[len] = '\0';

    return dup;
}