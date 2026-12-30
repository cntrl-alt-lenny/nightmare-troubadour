#include <nnsys/gfd.h>

extern TextureManager data_021ab47c;
typedef unsigned int u32;

extern VramNode *data_021ab480;
extern VramNode *data_021ab484;

extern int func_020329e8(VramNode **list, VramNode **freeList, u32 *addr, u32 size);

u32 func_02032d60(u32 size, int kind, int c) {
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
        result = func_020329e8(&data_021ab480, &data_021ab484, &addr, bytes);
    } else {
        result = func_020329e8(&data_021ab47c.head, &data_021ab484, &addr, bytes);
    }
    if (result == 0) {
        return 0;
    }
    offset = addr >> 3;
    units = bytes >> 4;
    return (units << 16) | (offset & 0xffff) | ((u32)kind << 31);
}
