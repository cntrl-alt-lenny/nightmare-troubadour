#include <nnsys/gfd.h>
typedef unsigned int u32;

extern VramNode *data_021ad904;

extern int func_020347a4(VramNode **list, VramNode **freeList, u32 a, u32 b);

int func_02034f38(u32 key) {
    u32 size = (key & 0xffff0000) >> 16;
    u32 addr = key & 0xffff;

    return func_020347a4(&data_021ad900.head, &data_021ad904, addr << 3, size << 3) == 0;
}
