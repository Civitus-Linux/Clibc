#include <ctype.h>

int main(void)
{
    int c;

    if (tolower('A') != 'a')
        return 1;
    if (tolower('M') != 'm')
        return 2;
    if (tolower('Z') != 'z')
        return 3;

    if (tolower('a') != 'a')
        return 4;
    if (tolower('z') != 'z')
        return 5;

    if (tolower('@') != '@')
        return 6;
    if (tolower('[') != '[')
        return 7;

    if (tolower('0') != '0')
        return 8;
    if (tolower(' ') != ' ')
        return 9;
    if (tolower('\0') != '\0')
        return 10;

    if (tolower(-1) != -1)
        return 11;
    if (tolower(0xC9) != 0xC9)
        return 12;
    if (tolower(0xff) != 0xff)
        return 13;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
        if (tolower(c) != waited)
            return 14;
    }

    return 0;
}