#include "nnsys/fnd_heap.h"
#include "nitro/gx_load.h"
#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/text.h"

extern void *data_02095670;
extern TextState data_020924d0;
extern void func_02007458(void *block, int group);
extern void func_020484c8(const void *start, u32 size);
extern void func_02007214(void *buffer);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

int func_ov020_0225fa20(char *string, int tileOffset) {
    void **heap = &data_02095670;
    int i;
    char *buffer;
    char (*blocks)[0x80];

    buffer = NNS_FndAllocFromExpHeapEx(*heap, 0x400, 4);
    if (buffer != 0) {
        func_02007458(buffer, 0);
    }
    Text_InitArea(&data_020924d0, 16, 2);
    MI_CpuClearFast(buffer, 0x400);
    Text_DrawWithOutline(&data_020924d0, string, buffer, 1, 2, 12);
    func_020484c8(buffer, 0x400);
    blocks = (char (*)[0x80])buffer;
    for (i = 0; i < 4; i++) {
        GXS_LoadOBJ(blocks[i], tileOffset + i * 0x100, 0x80);
        GXS_LoadOBJ(&blocks[i] + 4, tileOffset + (i * 2 + 1) * 0x80, 0x80);
    }
    func_02007214((Ov000TextureNode *)buffer);
    NNS_FndFreeToExpHeap(*heap, buffer);
    return data_020924d0.x;
}
