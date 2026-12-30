#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

extern u16 *G2S_GetBG3ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern TextState data_02093df0;

int func_ov010_021bc4b0(void *arg0) {
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x61c;
    *(volatile u32 *)0x0400101c = 0;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x3c00);
    Text_InitArea(&data_02093df0, 0x20, 0xf);
    Text_WriteMap(&data_02093df0, G2S_GetBG3ScrPtr(), 2, 1);
    return 1;
}
