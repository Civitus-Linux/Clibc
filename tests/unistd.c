#include <unistd.h>

int main(void)
{
    static const char msg[] = "unistd ok\n";
    size_t len = sizeof(msg) - 1;

    if (write(1, msg, len) != (long)len)
        return 1;
    if (write(-1, msg, 1) != -1)
        return 2;
    return 0;
}
