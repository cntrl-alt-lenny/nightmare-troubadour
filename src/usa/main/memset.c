#include "../game/runtime_string.h"
#include <runtime/string.h>

void *memset(void *dst, int value, unsigned int size) {
    Runtime_FillBytes(dst, value, size);
    return dst;
}
