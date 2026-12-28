#include <stdlib.h>

int
atoi(const char *str) {
    int n = 0;
    int neg = 0;

    while (*str == ' ' || (*str >= '\t' && *str <= '\r')) {
        str++;
    }
    if (*str == '+' || *str == '-') {
        neg = (*str++ == '-');
    }
    while (*str >= '0' && *str <= '9') {
        n = n * 10 - (*str++ - '0');
    }
    return neg ? n : -n;
}
