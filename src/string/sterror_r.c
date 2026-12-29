#include <errno.h>
#include <string.h>

int strerror_r(int errnum, char *buf, size_t buflen)
{
    const char *msg = strerror(errnum);
    size_t len = strlen(msg);

    if (strcmp(msg, "Unknown error") == 0) return EINVAL;

    if (len >= buflen)
    {
        if (buflen > 0)
        {
            memcpy(buf, msg, buflen - 1);
            buf[buflen - 1] = '\0';
        }
        return ERANGE;
    }

    memcpy(buf, msg, len+1);
    return 0;
}