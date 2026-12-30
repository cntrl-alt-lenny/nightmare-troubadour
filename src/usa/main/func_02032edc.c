#include <nnsys/gfd.h>

extern PaletteManager data_021ab498;
typedef unsigned int u32;

extern VramNode *data_021ab49c;

extern int func_02032748(VramNode **list, VramNode **freeList, u32 a, u32 b);

int func_02032edc(u32 key) {
    u32 size = (key & 0xffff0000) >> 16;
    u32 addr = key & 0xffff;

    return func_02032748(&data_021ab498.head, &data_021ab49c, addr << 3, size << 3) == 0;
}
