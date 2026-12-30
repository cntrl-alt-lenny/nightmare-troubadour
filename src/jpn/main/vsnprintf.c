#include "../game/format_text.h"

extern int func_02054ee4(int (*write)(void *, const char *, int), void *context, char *formatText,
    char *ap);

int vsnprintf(unsigned char *dst, unsigned int limit, const char *fmt, char *ap) {
    PrintBuffer buffer;
    int result;

    buffer.data = dst;
    buffer.limit = limit;
    buffer.cursor = 0;
    result = func_02054ee4(__StringWrite, &buffer, (char *)fmt, ap);
    if (dst == 0) {
        return result;
    }
    if ((unsigned int)result < limit) {
        dst[result] = 0;
        return result;
    }
    if (limit != 0) {
        (dst + limit)[-1] = 0;
    }
    return result;
}
