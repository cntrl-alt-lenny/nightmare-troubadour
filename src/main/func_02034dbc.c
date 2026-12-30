#include <nnsys/gfd.h>
typedef unsigned int u32;

extern VramNode *data_021ad8e8;
extern VramNode *data_021ad8ec;

extern int func_02034a44(VramNode **list, VramNode **freeList, u32 *addr, u32 size);

u32 func_02034dbc(u32 size, int kind, int c) {
    u32 addr;
    u32 bytes;
    u32 offset;
    u32 units;
    int result;

    if (size == 0) {
        bytes = 0x10;
    } else {
        bytes = (size + 0xf) & ~0xf;
    }
    if (bytes >= 0x7fff0) {
        return 0;
    }
    if (kind != 0) {
        result = func_02034a44(&data_021ad8e8, &data_021ad8ec, &addr, bytes);
    } else {
        result = func_02034a44(&data_021ad8e4.head, &data_021ad8ec, &addr, bytes);
    }
    if (result == 0) {
        return 0;
    }
    offset = addr >> 3;
    units = bytes >> 4;
    return (units << 16) | (offset & 0xffff) | ((u32)kind << 31);
}
