#include <errno.h>
#include <stdlib.h>
#include <string.h>

static const char abc[] = "abc";
static const char abcabc[] = "abcabc";

static int strerror_all_ok(void) {
  int i;

  for (i = 0; i <= 133; i++)
    if (strerror(i) == NULL || strerror(i)[0] == 0)
      return 1;
  return 0;
}

int main(void) {
  char b[32];
  char *r;
  char *q;
  char buf[64];
  char *s;

  if (memcpy(b, "abcd", 4) != b)
    return 1;

  if (memcmp(b, "abcd", 4) != 0)
    return 2;

  if (memcpy(b, "xyz", 0) != b)
    return 3;

  if (b[0] != 'a')
    return 4;

  if (strcpy(b, "abcdef"), memmove(b + 2, b, 4) != b + 2)
    return 5;

  if (strcmp(b, "ababcd") != 0)
    return 6;

  if (strcpy(b, "abcdef"), memmove(b, b + 2, 4) != b)
    return 7;

  if (strcmp(b, "cdefef") != 0)
    return 8;

  if (strcpy(b, "abc"), memmove(b, b + 1, 0) != b)
    return 9;

  if (strcmp(b, "abc") != 0)
    return 10;

  if (memset(b, '#', sizeof b), memset(b, 'x', 3) != b)
    return 11;

  if (b[0] != 'x' || b[1] != 'x' || b[2] != 'x')
    return 12;

  if (b[3] != '#')
    return 13;

  if (memset(b, 0x141, 1), b[0] != 'A')
    return 14;

  if (memset(b, 7, 0), b[0] != 'A')
    return 15;

  if (memcmp("abc", "abc", 3) != 0)
    return 16;

  if (memcmp("abc", "abd", 3) >= 0)
    return 17;

  if (memcmp("abd", "abc", 3) <= 0)
    return 18;

  if (memcmp("abc", "abd", 2) != 0)
    return 19;

  if (memcmp("abc", "xyz", 0) != 0)
    return 20;

  if (memcmp("\xff", "\x01", 1) <= 0)
    return 21;

  if (memcmp("a\0b", "a\0c", 3) >= 0)
    return 22;

  if (memchr(abcabc, 'b', 6) != abcabc + 1)
    return 23;

  if (memchr(abc, 'z', 3) != NULL)
    return 24;

  if (memchr(abcabc, 'c', 2) != NULL)
    return 25;

  if (memchr(abc, '\0', 4) != abc + 3)
    return 26;

  if (memchr(abc, 'b' + 256, 3) == NULL)
    return 27;

  if (memchr(abc, 'a', 0) != NULL)
    return 28;

  if (memchr("\xff", 0xff, 1) == NULL)
    return 29;

  if (memset(b, '#', sizeof b), memccpy(b, "abcde", 'c', 5) != b + 3)
    return 30;

  if (strncmp(b, "abc", 3) != 0 || b[3] != '#')
    return 31;

  if (memccpy(b, "abcde", 'z', 5) != NULL)
    return 32;

  if (memcmp(b, "abcde", 5) != 0)
    return 33;

  if (memccpy(b, "abc", 'a', 0) != NULL)
    return 34;

  if (memccpy(b, "a\xff", 0xff, 2) != b + 2)
    return 35;

  if (memccpy(b, "abc", 'a', 3) != b + 1)
    return 36;

  if (strlen("") != 0)
    return 37;

  if (strlen("a") != 1)
    return 38;

  if (strlen("abcdef") != 6)
    return 39;

  if (strlen("ab\0cd") != 2)
    return 40;

  if (strnlen("abc", 10) != 3)
    return 41;

  if (strnlen("abc", 2) != 2)
    return 42;

  if (strnlen("abc", 3) != 3)
    return 43;

  if (strnlen("abc", 0) != 0)
    return 44;

  if (strnlen("", 5) != 0)
    return 45;

  if (strcmp("abc", "abc") != 0)
    return 46;

  if (strcmp("abc", "abd") >= 0)
    return 47;

  if (strcmp("abd", "abc") <= 0)
    return 48;

  if (strcmp("ab", "abc") >= 0)
    return 49;

  if (strcmp("abc", "ab") <= 0)
    return 50;

  if (strcmp("", "") != 0)
    return 51;

  if (strcmp("", "a") >= 0)
    return 52;

  if (strcmp("\xff", "a") <= 0)
    return 53;

  if (strncmp("abcd", "abce", 3) != 0)
    return 54;

  if (strncmp("abcd", "abce", 4) >= 0)
    return 55;

  if (strncmp("abce", "abcd", 4) <= 0)
    return 56;

  if (strncmp("abc", "xyz", 0) != 0)
    return 57;

  if (strncmp("abc", "abd", 5) >= 0)
    return 58;

  if (strncmp("abc", "abc", 5) != 0)
    return 59;

  if (strncmp("\xff", "a", 1) <= 0)
    return 60;

  if (strcpy(b, "hello") != b)
    return 61;

  if (strcmp(b, "hello") != 0)
    return 62;

  if (strcpy(b, ""), b[0] != '\0')
    return 63;

  if (memset(b, '#', sizeof b), strcpy(b, "ab"), b[3] != '#')
    return 64;

  if ((r = strdup("abc")) == NULL)
    return 65;

  if (strcmp(r, "abc") != 0)
    return 66;

  if (r[3] != '\0')
    return 67;

  if (r == abc)
    return 68;

  if (r[0] = 'X', abc[0] != 'a')
    return 69;

  if ((r = strdup("")) == NULL)
    return 70;

  if (r[0] != '\0')
    return 71;

  if ((r = strdup("abc")) == (q = strdup("abc")))
    return 72;

  if (strcmp(q, "abc") != 0)
    return 73;

  if (memset(b, '#', sizeof b), strncpy(b, "abc", 5) != b)
    return 74;

  if (b[0] != 'a' || b[1] != 'b' || b[2] != 'c')
    return 75;

  if (b[3] != '\0' || b[4] != '\0')
    return 76;

  if (b[5] != '#')
    return 77;

  if (memset(b, '#', sizeof b), strncpy(b, "abcdef", 3),
      memcmp(b, "abc", 3) != 0)
    return 78;

  if (b[3] != '#')
    return 79;

  if (memset(b, '#', sizeof b), strncpy(b, "abc", 0), b[0] != '#')
    return 80;

  if (strcpy(b, "ab"), strcat(b, "cd") != b)
    return 81;

  if (strcmp(b, "abcd") != 0)
    return 82;

  if (strcpy(b, "ab"), strcat(b, ""), strcmp(b, "ab") != 0)
    return 83;

  if (b[0] = '\0', strcat(b, "xyz"), strcmp(b, "xyz") != 0)
    return 84;

  if (memset(b, '#', sizeof b), b[0] = 'a', b[1] = 'b', b[2] = '\0',
      strncat(b, "cdef", 2) != b)
    return 85;

  if (strcmp(b, "abcd") != 0)
    return 86;

  if (b[5] != '#')
    return 87;

  if (memset(b, '#', sizeof b), b[0] = 'a', b[1] = 'b', b[2] = '\0',
      strncat(b, "cdef", 4), strcmp(b, "abcdef") != 0)
    return 88;

  if (b[7] != '#')
    return 89;

  if (memset(b, '#', sizeof b), b[0] = 'a', b[1] = 'b', b[2] = '\0',
      strncat(b, "cdef", 10), strcmp(b, "abcdef") != 0)
    return 90;

  if (b[7] != '#')
    return 91;

  if (memset(b, '#', sizeof b), b[0] = 'a', b[1] = 'b', b[2] = '\0',
      strncat(b, "cdef", 0), strcmp(b, "ab") != 0)
    return 92;

  if (b[3] != '#')
    return 93;

  if (memset(b, '#', sizeof b), b[0] = 'a', b[1] = 'b', b[2] = '\0',
      strncat(b, "", 5), strcmp(b, "ab") != 0)
    return 94;

  if (memset(b, '#', sizeof b), b[0] = '\0', strncat(b, "xyz", 2),
      strcmp(b, "xy") != 0)
    return 95;

  if (b[3] != '#')
    return 96;

  if (strchr(abcabc, 'b') != abcabc + 1)
    return 97;

  if (strchr(abc, 'z') != NULL)
    return 98;

  if (strchr(abc, '\0') != abc + 3)
    return 99;

  if (strchr(abc, 'a' + 256) == NULL)
    return 100;

  if (strchr("", 'a') != NULL)
    return 101;

  if (strchr("", '\0') == NULL)
    return 102;

  if (strrchr(abcabc, 'b') != abcabc + 4)
    return 103;

  if (strrchr(abc, 'z') != NULL)
    return 104;

  if (strrchr(abc, '\0') != abc + 3)
    return 105;

  if (strrchr(abc, 'a') != abc)
    return 106;

  if (strrchr("", 'a') != NULL)
    return 107;

  if (strcoll("abc", "abc") != 0)
    return 108;

  if (strcoll("abc", "abd") >= 0)
    return 109;

  if (strcoll("abd", "abc") <= 0)
    return 110;

  if (strcoll("", "") != 0)
    return 111;

  if (strcoll("", "a") >= 0)
    return 112;

  if (strcoll("a", "") <= 0)
    return 113;

  if (strcoll("a", "ab") >= 0)
    return 114;

  if (strcoll("B", "a") >= 0)
    return 115;

  if (strcoll("\xc3", "z") <= 0)
    return 116;

  if (strcoll("\xff", "a") <= 0)
    return 117;

  if (strcoll("abc", "abd") != strcmp("abc", "abd"))
    return 118;

  if (strxfrm(NULL, "abc", 0) != 3)
    return 119;

  if (strxfrm(b, "abc", 10) != 3)
    return 120;

  if (strcmp(b, "abc") != 0)
    return 121;

  if (strxfrm(b, "abc", 4) != 3)
    return 122;

  if (strcmp(b, "abc") != 0)
    return 123;

  if (strxfrm(b, "abc", 3) != 3)
    return 124;

  if (strxfrm(b, "abc", 1) != 3)
    return 125;

  if (strxfrm(b, "", 10) != 0)
    return 126;

  if (b[0] != '\0')
    return 127;

  if (strcmp(strerror(0), "Success") != 0)
    return 128;

  if (strcmp(strerror(ENOENT), "No such file or directory") != 0)
    return 129;

  if (strcmp(strerror(EINVAL), "Invalid argument") != 0)
    return 130;

  if (strcmp(strerror(EACCES), "Permission denied") != 0)
    return 131;

  if (strcmp(strerror(ENOMEM), "Cannot allocate memory") != 0)
    return 132;

  if (strcmp(strerror(EDOM), "Numerical argument out of domain") != 0)
    return 133;

  if (strcmp(strerror(ERANGE), "Numerical result out of range") != 0)
    return 134;

  if (strcmp(strerror(EILSEQ),
             "Invalid or incomplete multibyte or wide character") != 0)
    return 135;

  if (strerror(-1) == NULL)
    return 136;

  if (strcmp(strerror(-1), "Unknown error") != 0)
    return 137;

  if (strerror(99999) == NULL)
    return 138;

  if (strcmp(strerror(99999), "Unknown error") != 0)
    return 139;

  if (strerror(41) == NULL)
    return 140;

  if (strerror(ENOENT) != strerror(ENOENT))
    return 141;

  if (strerror(EWOULDBLOCK) != strerror(EAGAIN))
    return 142;

  if (strerror(ENOTSUP) != strerror(EOPNOTSUPP))
    return 143;

  if (strerror_all_ok() != 0)
    return 144;

  if (strcmp(strerror(EUCLEAN), "Unknown error") != 0)
    return 145;

  if (strcmp(strerror(ENOKEY), "Unknown error") != 0)
    return 146;

  if (strcmp(strerror(ERFKILL), "Unknown error") != 0)
    return 147;

  memset(buf, '#', sizeof buf);
  if (strerror_r(ENOENT, buf, sizeof buf) != 0)
    return 148;

  if (strcmp(buf, strerror(ENOENT)) != 0)
    return 149;

  if (strerror_r(ENOENT, buf, 0) != ERANGE)
    return 150;

  buf[0] = '#';
  if (strerror_r(ENOENT, buf, 1) != ERANGE)
    return 151;

  if (buf[0] != '\0')
    return 152;

  memset(buf, '#', sizeof buf);
  if (strerror_r(ENOENT, buf, 4) != ERANGE)
    return 153;

  if (strcmp(buf, "No ") != 0)
    return 154;

  if (strerror_r(ENOENT, buf, sizeof "No such file or directory") != 0)
    return 155;

  if (strcmp(buf, "No such file or directory") != 0)
    return 156;

  if (strerror_r(99999, buf, sizeof buf) != EINVAL)
    return 157;

  if (strerror_r(-1, buf, sizeof buf) != EINVAL)
    return 158;

  if (strerror_r(EINVAL, buf, sizeof buf) != 0)
    return 159;

  if (strcmp(buf, "Invalid argument") != 0)
    return 160;

  s = "abcdef";
  if (strstr(s, "abc") != s)
    return 161;

  s = "abcdef";
  if (strstr(s, "def") != s + 3)
    return 162;

  if (strstr("abcdef", "xyz") != NULL)
    return 163;

  s = "abcdef";
  if (strstr(s, "cd") != s + 2)
    return 164;

  s = "abcabc";
  if (strstr(s, "abc") != s)
    return 165;

  if (strstr("abcabc", "abc") != strstr("abcabc", "abc"))
    return 166;

  s = "abcdef";
  if (strstr(s, "") != s)
    return 167;

  s = "";
  if (strstr(s, "") != s)
    return 168;

  if (strstr("", "a") != NULL)
    return 169;

  s = "a";
  if (strstr(s, "a") != s)
    return 170;

  if (strstr("a", "b") != NULL)
    return 171;

  s = "aaaaab";
  if (strstr(s, "aaab") != s + 2)
    return 172;

  s = "abababab";
  if (strstr(s, "abab") != s)
    return 173;

  s = "mississippi";
  if (strstr(s, "issi") != s + 1)
    return 174;

  if (strstr(s, "issip") != s + 4)
    return 175;

  if (strstr("abc", "abcd") != NULL)
    return 176;

  s = "abc";
  if (strstr(s, "bc") != s + 1)
    return 177;

  if (strstr(s, "c") != s + 2)
    return 178;

  if (strstr(s, "d") != NULL)
    return 179;

  s = "abcabcabc";
  if (strstr(s, "cab") != s + 2)
    return 180;

  s = strndup("Hello World", 5);
  if (s == NULL || strcmp(s, "Hello") != 0)
    return 181;
  free(s);

  s = strndup("Hello", 20);
  if (s == NULL || strcmp(s, "Hello") != 0)
    return 182;
  free(s);

  s = strndup("Hello", 0);
  if (s == NULL || strcmp(s, "") != 0)
    return 183;
  free(s);

  s = strndup("", 10);
  if (s == NULL || strcmp(s, "") != 0)
    return 184;
  free(s);

  if (strspn("12345abc", "0123456789") != 5)
    return 185;

  if (strspn("abc", "0123456789") != 0)
    return 186;

  if (strspn("aabbcc", "ab") != 4)
    return 187;

  if (strspn("abc", "abc") != 3)
    return 188;

  if (strspn("", "abc") != 0)
    return 189;

  if (strspn("abc", "") != 0)
    return 190;

  if (strspn("ba", "ab") != 2)
    return 191;

  if (strspn("abc", "cba") != 3)
    return 192;

  if (strspn("\xff\xfe", "\xff") != 1)
    return 193;

  if (strspn("aaa", "a") != 3)
    return 194;

  if (strspn("abcabc", "ab") != 2)
    return 195;

  if (strcspn("hello, world", ",!") != 5)
    return 196;

  if (strcspn("abc", "xyz") != 3)
    return 197;

  if (strcspn("abc", "a") != 0)
    return 198;

  if (strcspn("abc", "") != 3)
    return 199;

  if (strcspn("", "abc") != 0)
    return 200;

  if (strcspn("abcabc", "c") != 2)
    return 201;

  if (strcspn("abc", "cba") != 0)
    return 202;

  if (strcspn("a,b,c", ",") != 1)
    return 203;

  if (strcspn("\xff\xfe", "\xfe") != 1)
    return 204;

  if (strcspn("aaa", "b") != 3)
    return 205;

  if (strcspn("linha\n", "\n") != 5)
    return 206;

  const char s1[] = "hello, world";
  const char t[] = "abc";
  const char u[] = "\xff\xfe";

  if (strpbrk(s1, ",!") != s1 + 5)
    return 207;

  if (strpbrk(t, "xyz") != NULL)
    return 208;

  if (strpbrk(t, "a") != t)
    return 209;

  if (strpbrk(t, "") != NULL)
    return 210;

  if (strpbrk("", "abc") != NULL)
    return 211;

  if (strpbrk(t, "cb") != t + 1)
    return 212;

  if (strpbrk(t, "c") != t + 2)
    return 213;

  if (strpbrk(t, "cba") != t)
    return 214;

  if (strpbrk(u, "\xfe") != u + 1)
    return 215;

  if (strpbrk(s1, "\0x") != NULL)
    return 216;

  {
        char *t;

        {
            char a[] = "a b c";

            t = strtok(a, " ");
            if (t == NULL || strcmp(t, "a") != 0)
                return 217;

            t = strtok(NULL, " ");
            if (t == NULL || strcmp(t, "b") != 0)
                return 218;

            t = strtok(NULL, " ");
            if (t == NULL || strcmp(t, "c") != 0)
                return 219;

            if (strtok(NULL, " ") != NULL)
                return 220;

            if (strtok(NULL, " ") != NULL)
                return 221;
        }

        {
            char a[] = "  a  b  ";

            t = strtok(a, " ");
            if (t == NULL || strcmp(t, "a") != 0)
                return 222;

            t = strtok(NULL, " ");
            if (t == NULL || strcmp(t, "b") != 0)
                return 223;

            if (strtok(NULL, " ") != NULL)
                return 224;
        }

        {
            char a[] = "a,,b";

            t = strtok(a, ",");
            if (t == NULL || strcmp(t, "a") != 0)
                return 225;

            t = strtok(NULL, ",");
            if (t == NULL || strcmp(t, "b") != 0)
                return 226;

            if (strtok(NULL, ",") != NULL)
                return 227;
        }

        {
            char a[] = "a,b;c";

            t = strtok(a, ",;");
            if (t == NULL || strcmp(t, "a") != 0)
                return 228;

            t = strtok(NULL, ",;");
            if (t == NULL || strcmp(t, "b") != 0)
                return 229;

            t = strtok(NULL, ",;");
            if (t == NULL || strcmp(t, "c") != 0)
                return 230;
        }

        {
            char a[] = "";

            if (strtok(a, ",") != NULL)
                return 231;
        }

        {
            char a[] = ",,,";

            if (strtok(a, ",") != NULL)
                return 232;

            if (strtok(NULL, ",") != NULL)
                return 233;
        }

        {
            char a[] = "abc";

            t = strtok(a, ",");
            if (t == NULL || strcmp(t, "abc") != 0)
                return 234;

            if (strtok(NULL, ",") != NULL)
                return 235;
        }

        {
            char a[] = "a,b";

            t = strtok(a, ",");
            if (t != a)
                return 236;

            if (a[1] != '\0')
                return 237;
        }

        {
            char a[] = "a b,c";

            t = strtok(a, " ");
            if (t == NULL || strcmp(t, "a") != 0)
                return 238;

            t = strtok(NULL, ",");
            if (t == NULL || strcmp(t, "b") != 0)
                return 239;

            t = strtok(NULL, ",");
            if (t == NULL || strcmp(t, "c") != 0)
                return 240;
        }

        {
            char x[] = "x y";
            char y[] = ",,,";

            strtok(x, " ");

            if (strtok(y, ",") != NULL)
                return 241;

            if (strtok(NULL, ",") != NULL)
                return 242;
        }
    }

      {
        char a[] = "a b c";
        char *sv;
        char *t;

        t = strtok_r(a, " ", &sv);
        if (t == NULL || strcmp(t, "a") != 0)
            return 243;
        t = strtok_r(NULL, " ", &sv);
        if (t == NULL || strcmp(t, "b") != 0)
            return 243;
        t = strtok_r(NULL, " ", &sv);
        if (t == NULL || strcmp(t, "c") != 0)
            return 243;

        if (strtok_r(NULL, " ", &sv) != NULL)
            return 244;
        if (strtok_r(NULL, " ", &sv) != NULL)
            return 244;
    }

    {
        char a[] = "  a  b  ";
        char *sv;
        char *t;

        t = strtok_r(a, " ", &sv);
        if (t == NULL || strcmp(t, "a") != 0)
            return 245;
        t = strtok_r(NULL, " ", &sv);
        if (t == NULL || strcmp(t, "b") != 0)
            return 245;
        if (strtok_r(NULL, " ", &sv) != NULL)
            return 245;
    }

    {
        char a[] = "a,,b";
        char *sv;
        char *t;

        t = strtok_r(a, ",", &sv);
        if (t == NULL || strcmp(t, "a") != 0)
            return 246;
        t = strtok_r(NULL, ",", &sv);
        if (t == NULL || strcmp(t, "b") != 0)
            return 246;
        if (strtok_r(NULL, ",", &sv) != NULL)
            return 246;
    }

    {
        char a[] = "a,b;c";
        char *sv;
        char *t;

        t = strtok_r(a, ",;", &sv);
        if (t == NULL || strcmp(t, "a") != 0)
            return 247;
        t = strtok_r(NULL, ",;", &sv);
        if (t == NULL || strcmp(t, "b") != 0)
            return 247;
        t = strtok_r(NULL, ",;", &sv);
        if (t == NULL || strcmp(t, "c") != 0)
            return 247;
    }

    {
        char a[] = "";
        char *sv;

        if (strtok_r(a, ",", &sv) != NULL)
            return 248;
    }

    {
        char a[] = ",,,";
        char *sv;

        if (strtok_r(a, ",", &sv) != NULL)
            return 249;
        if (strtok_r(NULL, ",", &sv) != NULL)
            return 249;
    }

    {
        char a[] = "abc";
        char *sv;
        char *t;

        t = strtok_r(a, ",", &sv);
        if (t == NULL || strcmp(t, "abc") != 0)
            return 250;
        if (strtok_r(NULL, ",", &sv) != NULL)
            return 250;
    }

    {
        char a[] = "a,b";
        char *sv;

        if (strtok_r(a, ",", &sv) != a)
            return 251;
        if (a[1] != '\0')
            return 251;
    }

    {
        char x[] = "x y";
        char y[] = ",,,";
        char *sv;

        strtok_r(x, " ", &sv);
        if (strtok_r(y, ",", &sv) != NULL)
            return 252;
        if (strtok_r(NULL, ",", &sv) != NULL)
            return 252;
    }

    {
        char a[] = "a b";
        char b[] = "x y";
        char *sa;
        char *sb;
        char *t;

        t = strtok_r(a, " ", &sa);
        if (t == NULL || strcmp(t, "a") != 0)
            return 253;
        t = strtok_r(b, " ", &sb);
        if (t == NULL || strcmp(t, "x") != 0)
            return 253;

        t = strtok_r(NULL, " ", &sa);
        if (t == NULL || strcmp(t, "b") != 0)
            return 254;
        t = strtok_r(NULL, " ", &sb);
        if (t == NULL || strcmp(t, "y") != 0)
            return 254;

        if (strtok_r(NULL, " ", &sa) != NULL)
            return 255;
        if (strtok_r(NULL, " ", &sb) != NULL)
            return 255;
    }

  return 0;
}
