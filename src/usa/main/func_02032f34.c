#include <nnsys/gfd.h>

extern PaletteManager data_021ab498;
typedef unsigned int u32;

extern VramNode *data_021ab49c;

extern int func_020328a4(VramNode **list, VramNode **freeList, u32 *addr, u32 size, u32 align);
extern int func_02032748(VramNode **list, VramNode **freeList, u32 a, u32 b);

u32 func_02032f34(u32 bytes, int low, int unusedDirection) {
    u32 addr;
    int result;
    u32 size;

    if (bytes == 0) {
        size = 8;
    } else {
        size = (bytes + 7) & ~7;
    }
    if (size >= 0x7fff8) {
        return 0;
    }
    if (low != 0) {
        result = func_020328a4(&data_021ab498.head, &data_021ab49c, &addr, size, 8);
        if (addr + size > 0x10000) {
            func_02032748(&data_021ab498.head, &data_021ab49c, addr, size);
            return 0;
        }
    } else {
        result = func_020328a4(&data_021ab498.head, &data_021ab49c, &addr, size, 16);
    }
    if (result != 0) {
        return ((size >> 3) << 16) | ((addr >> 3) & 0xffff);
    } else {
        return 0;
    }
}
