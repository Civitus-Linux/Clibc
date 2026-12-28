#include <locale.h>
#include <string.h>

char *setlocale(int category, const char *locale)
{
    if (category < 0 || category > LC_ALL) return NULL;
    if (locale == NULL || strcmp(locale, "") == 0 || strcmp(locale, "C") == 0 || strcmp(locale, "POSIX") == 0) return "C";
    return NULL;
}