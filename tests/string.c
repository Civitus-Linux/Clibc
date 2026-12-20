#include <stddef.h>
#include <string.h>

int main(void)
{
    char buf[16];

    if (strlen("abc") != 3)
        return 1;
    if (strnlen("abcdef", 3) != 3)
        return 2;
    if (strcmp("abc", "abd") >= 0)
        return 3;
    if (strncmp("abc", "abd", 2) != 0)
        return 4;

    strcpy(buf, "hi");
    if (buf[0] != 'h' || buf[1] != 'i' || buf[2] != 0)
        return 5;

    strncpy(buf, "xy", 4);
    if (buf[0] != 'x' || buf[1] != 'y' || buf[2] != 0 || buf[3] != 0)
        return 6;

    if (memcmp("abc", "abc", 3) != 0)
        return 7;
    if (memchr("abc", 'b', 3) == NULL)
        return 8;
    if (strchr("abc", 'c') == NULL)
        return 9;
    if (strrchr("abca", 'a') == NULL || strrchr("abca", 'a')[1] != 0)
        return 10;

    memset(buf, 'z', 4);
    if (buf[0] != 'z' || buf[3] != 'z')
        return 11;

    memmove(buf + 2, buf, 2);
    if (buf[2] != 'z' || buf[3] != 'z')
        return 12;

    if (memccpy(buf, "ab,cd", ',', 5) != buf + 3)
        return 13;

    if (memcmp(buf, "ab,", 3) != 0)
        return 14;

    if (memccpy(buf, "abcde", 'z', 5) != NULL)
        return 15;

    if (memccpy(buf, "abc", 'a', 0) != NULL)
        return 16;

    if (memccpy(buf, "a\xff", 0xff, 2) != buf + 2)
        return 17;

    return 0;
}