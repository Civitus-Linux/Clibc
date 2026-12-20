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

    if (toupper('a') != 'A')
        return 15;
    if (toupper('m') != 'M')
        return 16;
    if (toupper('z') != 'Z')
        return 17;

    if (toupper('A') != 'A')
        return 18;
    if (toupper('Z') != 'Z')
        return 19;

    if (toupper('`') != '`')
        return 20;
    if (toupper('{') != '{')
        return 21;

    if (toupper('0') != '0')
        return 22;
    if (toupper(' ') != ' ')
        return 23;
    if (toupper('\0') != '\0')
        return 24;

    if (toupper(-1) != -1)
        return 25;
    if (toupper(0xE9) != 0xE9)
        return 26;
    if (toupper(0xff) != 0xff)
        return 27;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c;
        if (toupper(c) != waited)
            return 28;
    }

    for (c = 'a'; c <= 'z'; c++) {
        if (tolower(toupper(c)) != c)
            return 29;
    }

    if (!isalpha('A'))
        return 30;
    if (!isalpha('M'))
        return 31;
    if (!isalpha('Z'))
        return 32;
    if (!isalpha('a'))
        return 33;
    if (!isalpha('m'))
        return 34;
    if (!isalpha('z'))
        return 35;

    if (isalpha('@'))
        return 36;
    if (isalpha('['))
        return 37;
    if (isalpha('`'))
        return 38;
    if (isalpha('{'))
        return 39;
    if (isalpha('_'))
        return 40;

    if (isalpha('0'))
        return 41;
    if (isalpha('9'))
        return 42;
    if (isalpha(' '))
        return 43;
    if (isalpha('\0'))
        return 44;

    if (isalpha(-1))
        return 45;
    if (isalpha(0xC9))
        return 46;
    if (isalpha(0xff))
        return 47;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        if ((isalpha(c) != 0) != waited)
            return 48;
    }

    if (!isdigit('0'))
        return 49;
    if (!isdigit('5'))
        return 50;
    if (!isdigit('9'))
        return 51;

    if (isdigit('/'))
        return 52;
    if (isdigit(':'))
        return 53;

    if (isdigit('a'))
        return 54;
    if (isdigit(' '))
        return 55;

    if (isdigit(0))
        return 56;
    if (isdigit(5))
        return 57;

    if (isdigit(-1))
        return 58;

    for (c = 0; c < 256; c++) {
        int waited = (c >= '0' && c <= '9');
        if ((isdigit(c) != 0) != waited)
            return 59;
    }

    if (!isalnum('A'))
        return 60;
    if (!isalnum('z'))
        return 61;
    if (!isalnum('0'))
        return 62;
    if (!isalnum('9'))
        return 63;

    if (isalnum('_'))
        return 64;
    if (isalnum('@'))
        return 65;
    if (isalnum('['))
        return 66;
    if (isalnum('/'))
        return 67;
    if (isalnum(':'))
        return 68;
    if (isalnum(' '))
        return 69;

    if (isalnum(-1))
        return 70;
    if (isalnum(0xC9))
        return 71;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
        if ((isalnum(c) != 0) != waited)
            return 72;
    }

    if (!isupper('A'))
        return 73;
    if (!isupper('M'))
        return 74;
    if (!isupper('Z'))
        return 75;

    if (isupper('a'))
        return 76;
    if (isupper('z'))
        return 77;

    if (isupper('@'))
        return 78;
    if (isupper('['))
        return 79;

    if (isupper('0'))
        return 80;
    if (isupper(' '))
        return 81;

    if (isupper(-1))
        return 82;
    if (isupper(0xC9))
        return 83;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 'A' && c <= 'Z');
        if ((isupper(c) != 0) != waited)
            return 84;
    }

    if (!islower('a'))
        return 85;
    if (!islower('m'))
        return 86;
    if (!islower('z'))
        return 87;

    if (islower('A'))
        return 88;
    if (islower('Z'))
        return 89;

    if (islower('`'))
        return 90;
    if (islower('{'))
        return 91;

    if (islower('0'))
        return 92;
    if (islower(' '))
        return 93;

    if (islower(-1))
        return 94;
    if (islower(0xE9))
        return 95;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 'a' && c <= 'z');
        if ((islower(c) != 0) != waited)
            return 96;
    }

    if (!isspace(' '))
        return 97;
    if (!isspace('\t'))
        return 98;
    if (!isspace('\n'))
        return 99;
    if (!isspace('\v'))
        return 100;
    if (!isspace('\f'))
        return 101;
    if (!isspace('\r'))
        return 102;

    if (isspace('a'))
        return 103;
    if (isspace('0'))
        return 104;
    if (isspace('\0'))
        return 105;

    if (isspace(8))
        return 106;
    if (isspace(14))
        return 107;
    if (isspace(31))
        return 108;
    if (isspace(33))
        return 109;

    if (isspace(-1))
        return 110;
    if (isspace(0xA0))
        return 111;

    for (c = 0; c < 256; c++) {
        int waited = (c == ' ') || (c >= '\t' && c <= '\r');
        if ((isspace(c) != 0) != waited)
            return 112;
    }

    if (!isblank(' '))
        return 113;
    if (!isblank('\t'))
        return 114;

    if (isblank('\n'))
        return 115;
    if (isblank('\v'))
        return 116;
    if (isblank('\f'))
        return 117;
    if (isblank('\r'))
        return 118;

    if (isblank('a'))
        return 119;
    if (isblank('0'))
        return 120;
    if (isblank('\0'))
        return 121;

    if (isblank(8))
        return 122;
    if (isblank(31))
        return 123;
    if (isblank(33))
        return 124;

    if (isblank(-1))
        return 125;
    if (isblank(0xA0))
        return 126;

    for (c = 0; c < 256; c++) {
        int waited = (c == ' ') || (c == '\t');
        if ((isblank(c) != 0) != waited)
            return 127;
    }

    if (!iscntrl(0))
        return 128;
    if (!iscntrl('\t'))
        return 129;
    if (!iscntrl('\n'))
        return 130;
    if (!iscntrl(31))
        return 131;
    if (!iscntrl(127))
        return 132;

    if (iscntrl(32))
        return 133;
    if (iscntrl('a'))
        return 134;
    if (iscntrl('0'))
        return 135;
    if (iscntrl(126))
        return 136;

    if (iscntrl(128))
        return 137;
    if (iscntrl(0xff))
        return 138;

    if (iscntrl(-1))
        return 139;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 0 && c <= 31) || c == 127;
        if ((iscntrl(c) != 0) != waited)
            return 140;
    }

    if (!isprint(' '))
        return 141;
    if (!isprint('~'))
        return 142;
    if (!isprint('a'))
        return 143;
    if (!isprint('0'))
        return 144;

    if (isprint(31))
        return 145;
    if (isprint(127))
        return 146;
    if (isprint('\n'))
        return 147;
    if (isprint('\t'))
        return 148;
    if (isprint(0))
        return 149;

    if (isprint(128))
        return 150;
    if (isprint(0xff))
        return 151;

    if (isprint(-1))
        return 152;

    for (c = 0; c < 256; c++) {
        int waited = (c >= ' ' && c <= '~');
        if ((isprint(c) != 0) != waited)
            return 153;
    }

    for (c = 0; c < 128; c++) {
        if ((isprint(c) != 0) == (iscntrl(c) != 0))
            return 154;
    }

    if (!isgraph('!'))
        return 155;
    if (!isgraph('~'))
        return 156;
    if (!isgraph('a'))
        return 157;
    if (!isgraph('0'))
        return 158;

    if (isgraph(' '))
        return 159;
    if (isgraph(127))
        return 160;
    if (isgraph('\n'))
        return 161;
    if (isgraph('\t'))
        return 162;
    if (isgraph(0))
        return 163;

    if (isgraph(128))
        return 164;
    if (isgraph(0xff))
        return 165;

    if (isgraph(-1))
        return 166;

    for (c = 0; c < 256; c++) {
        int waited = (c >= '!' && c <= '~');
        if ((isgraph(c) != 0) != waited)
            return 167;
    }

    for (c = 0; c < 256; c++) {
        if ((isprint(c) != 0) != ((isgraph(c) != 0) || c == ' '))
            return 168;
    }

        int n;

    if (!ispunct('!'))
        return 169;
    if (!ispunct('/'))
        return 170;
    if (!ispunct(':'))
        return 171;
    if (!ispunct('@'))
        return 172;
    if (!ispunct('['))
        return 173;
    if (!ispunct('_'))
        return 174;
    if (!ispunct('`'))
        return 175;
    if (!ispunct('{'))
        return 176;
    if (!ispunct('~'))
        return 177;

    if (ispunct('a'))
        return 178;
    if (ispunct('Z'))
        return 179;
    if (ispunct('0'))
        return 180;
    if (ispunct('9'))
        return 181;
    if (ispunct(' '))
        return 182;
    if (ispunct('\n'))
        return 183;
    if (ispunct(127))
        return 184;
    if (ispunct(128))
        return 185;
    if (ispunct(-1))
        return 186;

    for (c = 0; c < 256; c++) {
        int waited = (c >= '!' && c <= '~') && !((c >= '0' && c <= '9') ||
                     (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'));
        if ((ispunct(c) != 0) != waited)
            return 187;
    }

    n = 0;
    for (c = 0; c < 256; c++) {
        if (ispunct(c))
            n++;
    }
    if (n != 32)
        return 188;

    if (!isxdigit('0'))
        return 189;
    if (!isxdigit('5'))
        return 190;
    if (!isxdigit('9'))
        return 191;

    if (!isxdigit('a'))
        return 192;
    if (!isxdigit('f'))
        return 193;
    if (!isxdigit('A'))
        return 194;
    if (!isxdigit('F'))
        return 195;

    if (isxdigit('/'))
        return 196;
    if (isxdigit(':'))
        return 197;
    if (isxdigit('g'))
        return 198;
    if (isxdigit('G'))
        return 199;

    if (isxdigit(' '))
        return 200;
    if (isxdigit('\n'))
        return 201;
    if (isxdigit('\0'))
        return 202;

    if (isxdigit(-1))
        return 203;
    if (isxdigit(0xC9))
        return 204;
    if (isxdigit(0xff))
        return 205;

    for (c = 0; c < 256; c++) {
        int waited = (c >= '0' && c <= '9') ||
                     (c >= 'a' && c <= 'f') ||
                     (c >= 'A' && c <= 'F');

        if ((isxdigit(c) != 0) != waited)
            return 206;
    }

        if (!isascii(0))
        return 207;
    if (!isascii(1))
        return 208;
    if (!isascii(65))
        return 209;
    if (!isascii('A'))
        return 210;
    if (!isascii('z'))
        return 211;
    if (!isascii(127))
        return 212;

    if (isascii(-1))
        return 213;
    if (isascii(128))
        return 214;
    if (isascii(255))
        return 215;
    if (isascii(256))
        return 216;

    for (c = 0; c < 256; c++) {
        int waited = (c >= 0 && c <= 127);

        if ((isascii(c) != 0) != waited)
            return 217;
    }

    if (isascii(-128))
        return 218;
    if (isascii(-100))
        return 219;
    if (isascii(1000))
        return 220;

            if (toascii(0) != 0)
        return 221;
    if (toascii(1) != 1)
        return 222;
    if (toascii(65) != 65)
        return 223;
    if (toascii('A') != 'A')
        return 224;
    if (toascii('z') != 'z')
        return 225;
    if (toascii(127) != 127)
        return 226;

    if (toascii(128) != 0)
        return 227;
    if (toascii(129) != 1)
        return 228;
    if (toascii(255) != 127)
        return 229;

    if (toascii(256) != 0)
        return 230;
    if (toascii(257) != 1)
        return 231;

    if (toascii(-1) != 127)
        return 232;
    if (toascii(-128) != 0)
        return 233;

    for (c = 0; c < 512; c++) {
        if (toascii(c) != (c & 0x7f))
            return 234;
    }

    for (c = 0; c < 128; c++) {
        if (toascii(c) != c)
            return 235;
    }

    return 0;
}