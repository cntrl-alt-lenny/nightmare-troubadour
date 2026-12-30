#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

extern u16 data_02060934[];
extern TextState data_02093df0;

extern u16 *G2_GetBG3ScrPtr(void);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov007_021b6f04(void *arg0) {
    volatile u16 *control = (volatile u16 *)0x0400000e;

    *control &= ~3;
    *control = (*control & 0x43) | 0x604;
    *(volatile u32 *)0x0400001c = 0;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    GX_LoadBGPltt(data_02060934, 0x20, 0x20);
    Text_InitArea(&data_02093df0, 32, 2);
    Text_WriteMap(&data_02093df0, G2_GetBG3ScrPtr() + 0x2c0, 5, 1);
    Text_InitArea(&data_02093df0, 32, 2);
    Text_WriteMap(&data_02093df0, G2_GetBG3ScrPtr(), 0x45, 1);
    return 1;
}
