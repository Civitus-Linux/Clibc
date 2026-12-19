#include <stdint.h>
#include <stdlib.h>

int main(void)
{
    char *p;
    int i;

    p = malloc(32);
    if (!p)
        return 1;
    if (((uintptr_t)p & 15) != 0)
        return 2;

    for (i = 0; i < 32; i++)
        p[i] = (char)i;

    if (malloc(0) == NULL)
        return 3;

    free(p);
    return 0;
}
