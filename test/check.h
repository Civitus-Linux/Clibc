#ifndef CHECK_H
#define CHECK_H

long write(int, const void *, unsigned long);

static int failures;

static void puts_(const char *s) {
    unsigned long n = 0;
    while (s[n]) n++;
    write(1, s, n);
}

#define CHECK(cond) do { \
    if (!(cond)) { puts_("FAIL: " #cond "\n"); failures++; } \
} while (0)

#endif