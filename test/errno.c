#include "check.h"
#include <errno.h>

int main(void) {
    long r;

    errno = 0;
    r = write(-1, "x", 1);
    CHECK(r == -1);
    CHECK(errno == EBADF);

    errno = 0;
    r = write(1, "ok\n", 3);
    CHECK(r == 3);
    CHECK(errno == 0);

    errno = 0;
    r = write(1, (void *)1, 1);
    CHECK(r == -1);
    CHECK(errno == EFAULT);

    if (failures) {
        puts_("test_errno: FALHOU\n");
        return 1;
    }
    puts_("test_errno: OK\n");
    return 0;
}