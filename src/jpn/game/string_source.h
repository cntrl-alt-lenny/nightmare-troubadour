/* game/string_source.h: a text that the C library's number readers take one character at a time.
 *
 * From our own matched code. */
#ifndef GAME_STRING_SOURCE_H_
#define GAME_STRING_SOURCE_H_

typedef int (*CharSource)(void *context, int ch, int action);

typedef struct StringSource {
    const char *cursor; /* 0x00 */
    int atEnd;          /* 0x04: a read has met the NUL */
} StringSource;

extern unsigned int __strtoul(int base, int limit, CharSource fn, void *src, int *consumed,
    int *negative, int *overflow);

#endif
