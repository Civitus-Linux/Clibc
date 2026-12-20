#include <libgen.h>
#include <string.h>

int main(void)
{
    char path1[] = "foo/bar";
    char path2[] = "foo/bar/";
    char path3[] = "/";
    char path4[] = "///";
    char path5[] = "";

    if (strcmp(basename(path1), "bar") != 0)
        return 1;
    if (strcmp(basename(path2), "bar") != 0)
        return 2;
    if (strcmp(basename(path3), "/") != 0)
        return 3;
    if (strcmp(basename(path4), "/") != 0)
        return 4;
    if (strcmp(basename(path5), ".") != 0)
        return 5;

    return 0;
}
