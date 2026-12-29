#include <string.h>

char *strstr(const char *haystack, const char *needle)
{
    int i=0, j=0;

    if (needle[0] == '\0') return (char *)haystack;

    while (haystack[i] != '\0')
    {
        j=0;
        while (needle[j] != '\0' && haystack[i + j] == needle[j]) j++;
        if (needle[j] == '\0') return (char *)&haystack[i];
        i++;
    }
    return NULL;
}