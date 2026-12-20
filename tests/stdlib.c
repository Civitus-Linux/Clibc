#include <limits.h>
#include <stdlib.h>

int main(void)
{
    if (atoi("0") != 0)
        return 1;
    if (atoi("42") != 42)
        return 2;
    if (atoi("  42") != 42)
        return 3;
    if (atoi("\t\n\v\f\r42") != 42)
        return 4;
    if (atoi("+42") != 42)
        return 5;
    if (atoi("-42") != -42)
        return 6;
    if (atoi("   -0042abc") != -42)
        return 7;
    if (atoi("12 34") != 12)
        return 8;
    if (atoi("0x10") != 0)
        return 9;
    if (atoi("abc") != 0)
        return 10;
    if (atoi("") != 0)
        return 11;
    if (atoi("+") != 0)
        return 12;
    if (atoi("-") != 0)
        return 13;
    if (atoi("  -  5") != 0)
        return 14;
    if (atoi("2147483647") != INT_MAX)
        return 15;
    if (atoi("-2147483648") != INT_MIN)
        return 16;

    return 0;
}
