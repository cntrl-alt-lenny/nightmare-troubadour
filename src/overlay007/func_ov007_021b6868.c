#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

typedef struct {
    char pad0[0x1c];
    int unk1c;
} Struct_ov007_021b6868;

extern u16 data_02060934[];
extern TextState data_02093df0;

extern u16 *G2S_GetBG3ScrPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov007_021b6868(Struct_ov007_021b6868 *arg0) {
    volatile u16 *control = (volatile u16 *)0x0400100e;

    *control &= ~3;
    *control = (*control & 0x43) | 0x604;
    *(volatile u32 *)0x0400101c = (0x1ff0000 & (-(u32)arg0->unk1c << 16)) | 0x1f8;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);
    GXS_LoadBGPltt(data_02060934, 0x20, 0x20);
    Text_InitArea(&data_02093df0, 30, 32);
    Text_WriteMap(&data_02093df0, G2S_GetBG3ScrPtr(), 2, 1);
    return 1;
}
