#include "../game/save_io.h"
typedef unsigned int u32;

u32 func_02008f98(const void *source, int size) {
    const u32 *data = source;
    int i;
    u32 checksum = 0x12345678;
    int count = size / 4;

    for (i = 1; i < count; i++) {
        checksum ^= data[i];
    }
    return checksum;
}
