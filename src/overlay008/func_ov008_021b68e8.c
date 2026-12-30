#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)

extern TextState data_02093df0;
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov008_021b68e8(void *arg0) {
    REG_DB_BG0CNT &= ~3;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x10;
    REG_DB_BG0OFS = 0x1b801d8;
    MI_CpuClearFast(G2S_GetBG0ScrPtr(), 0x800);
    Text_InitArea(&data_02093df0, 0x16, 8);
    Text_WriteMap(&data_02093df0, G2S_GetBG0ScrPtr(), 2, 1);
    return 1;
}
