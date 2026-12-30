#include <nnsys/gfd.h>

extern TextureManager data_021ab37c;
typedef unsigned int u32;

extern VramNode *data_021ab380;
extern VramNode *data_021ab384;

extern int func_020329a8(VramNode **list, VramNode **freeList, u32 *addr, u32 size);

u32 func_02032d20(u32 size, int kind, int c) {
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
        result = func_020329a8(&data_021ab380, &data_021ab384, &addr, bytes);
    } else {
        result = func_020329a8(&data_021ab37c.head, &data_021ab384, &addr, bytes);
    }
    if (result == 0) {
        return 0;
    }
    offset = addr >> 3;
    units = bytes >> 4;
    return (units << 16) | (offset & 0xffff) | ((u32)kind << 31);
}
