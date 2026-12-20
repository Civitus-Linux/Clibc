#include <strings.h>

int main(void)
{
    if (strcasecmp("Hello", "HELLO") != 0)
        return 1;

    if (strcasecmp("abc", "abd") >= 0)
        return 2;

    if (strcasecmp("DOG", "cat") <= 0)
        return 3;

    return 0;
}