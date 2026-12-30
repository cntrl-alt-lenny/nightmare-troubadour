#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct TextState {
    u32 width, height;
    int x, y;
    char pad10[0x24];
} TextState;

extern void *data_02096f90;
extern TextState data_02093df0;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void DC_FlushRange(const void *start, u32 size);
extern void GXS_LoadOBJ(void *src, int off, u32 len);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

int func_ov020_02261fcc(char *string, int tileOffset) {
    void **heap = &data_02096f90;
    int i;
    char *buffer;
    char (*blocks)[0x80];

    buffer = NNS_FndAllocFromExpHeapEx(*heap, 0x400, 4);
    if (buffer != 0) {
        func_02007564(buffer, 0);
    }
    Text_InitArea(&data_02093df0, 16, 2);
    MI_CpuClearFast(buffer, 0x400);
    Text_DrawWithOutline(&data_02093df0, string, buffer, 1, 2, 12);
    DC_FlushRange(buffer, 0x400);
    blocks = (char (*)[0x80])buffer;
    for (i = 0; i < 4; i++) {
        GXS_LoadOBJ(blocks[i], tileOffset + i * 0x100, 0x80);
        GXS_LoadOBJ(&blocks[i] + 4, tileOffset + (i * 2 + 1) * 0x80, 0x80);
    }
    func_02007320((Ov000TextureNode *)buffer);
    NNS_FndFreeToExpHeap(*heap, buffer);
    return data_02093df0.x;
}
