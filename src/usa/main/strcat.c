#include <runtime/string.h>
char *strcat(char *dst, const char *source) {
    const unsigned char *src = (const unsigned char *)source;
    unsigned char *p = (unsigned char *)dst;

    while (*p++) {
    }
    p--;
    while ((*p++ = *src++) != 0) {
    }
    return dst;
}
