#include <strings.h>

int main(void)
{
    if (strcasecmp("Hello", "HELLO") != 0)
        return 1;

    if (strcasecmp("abc", "abd") >= 0)
        return 2;

    if (strcasecmp("DOG", "cat") <= 0)
        return 3;

    if (strncasecmp("HELLO", "hello", 5) != 0)
        return 4;

    if (strncasecmp("abc", "abd", 2) != 0)
        return 5;

    if (strncasecmp("abc", "abd", 3) >= 0)
        return 6;

    return 0;
}