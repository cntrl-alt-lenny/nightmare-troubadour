#include <nnsys/gfd.h>

extern TextureManager data_021ab47c;
typedef unsigned int u32;

extern VramNode *data_021ab480;
extern VramNode *data_021ab484;

extern int func_02032748(VramNode **list, VramNode **freeList, u32 a, u32 b);

int func_02032cd0(u32 key) {
    u32 addr = (key & 0xffff) << 3;
    u32 size = ((key & 0x7fff0000) >> 16) << 4;
    u32 kind = (key & 0x80000000) >> 31;
    int result;

    if (size != 0) {
        if (kind != 0) {
            result = func_02032748(&data_021ab480, &data_021ab484, addr, size);
        } else {
            result = func_02032748(&data_021ab47c.head, &data_021ab484, addr, size);
        }
        if (result != 0) {
            return 0;
        }
        return 1;
    }
    return 2;
}
