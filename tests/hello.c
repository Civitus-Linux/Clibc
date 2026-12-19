#include <unistd.h>

int main(void)
{
    static const char msg[] = "hello from Clibc\n";
    size_t len = sizeof(msg) - 1;

    if (write(1, msg, len) != (long)len)
        return 1;
    return 0;
}
