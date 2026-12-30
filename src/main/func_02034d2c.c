#include <nnsys/gfd.h>
typedef unsigned int u32;

extern VramNode *data_021ad8e8;
extern VramNode *data_021ad8ec;

extern int func_020347a4(VramNode **list, VramNode **freeList, u32 a, u32 b);

int func_02034d2c(u32 key) {
    u32 addr = (key & 0xffff) << 3;
    u32 size = ((key & 0x7fff0000) >> 16) << 4;
    u32 kind = (key & 0x80000000) >> 31;
    int result;

    if (size != 0) {
        if (kind != 0) {
            result = func_020347a4(&data_021ad8e8, &data_021ad8ec, addr, size);
        } else {
            result = func_020347a4(&data_021ad8e4.head, &data_021ad8ec, addr, size);
        }
        if (result != 0) {
            return 0;
        }
        return 1;
    }
    return 2;
}
