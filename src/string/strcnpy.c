char *strcpy(char *dst, const char *src)
{
    char *s = dst;

    while ((*s++ = *src++) != 0);
    return dst;
}