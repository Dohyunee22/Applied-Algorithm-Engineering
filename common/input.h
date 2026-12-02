#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

static inline int read_token(char *s, size_t cap)
{
    int c;
    size_t n = 0;
    int overflow = 0;

    if (cap < 2)
        return 0;

    do {
        c = getchar();
    } while (c != EOF && isspace((unsigned char)c));

    if (c == EOF)
        return 0;

    while (c != EOF && !isspace((unsigned char)c)) {
        if (n + 1 < cap)
            s[n++] = (char)c;
        else
            overflow = 1;

        c = getchar();
    }

    s[n] = '\0';

    return !overflow;
}

static inline int read_int(int *out, int lo, int hi)
{
    char token[64];
    char *end;
    long value;

    if (!read_token(token, sizeof token))
        return 0;

    errno = 0;
    value = strtol(token, &end, 10);

    if (errno || end == token || *end ||
        value < lo || value > hi)
        return 0;

    *out = (int)value;
    return 1;
}

static inline int invalid_input(void)
{
    fprintf(stderr, "Invalid input or boundary violation.\n");
    return 1;
}

#endif
