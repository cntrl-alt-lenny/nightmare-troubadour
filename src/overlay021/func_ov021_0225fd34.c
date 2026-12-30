#include "game/memory_clear.h"
#include "game/ov021_shared.h"

extern void *G2S_GetBG2CharPtr(void);
extern void *G2S_GetBG2ScrPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern TextState data_02093df0;

#define REG_DB_BG2CNT (*(volatile u16 *)0x400100c)
#define REG_DB_BG2OFS (*(volatile u32 *)0x4001018)

extern u16 data_02060934[];

void func_ov021_0225fd34(int arg0) {
    char *tiles;
    char *string;

    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 2;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x20c;
    Text_InitArea(&data_02093df0, 0x20, 2);
    tiles = (char *)G2S_GetBG2CharPtr() + 0x20;
    string = GameText_Get((arg0 != 0 ? 1 : 0) + 0xcf);
    MI_CpuClearFast(tiles, 0x800);
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x600);
    Text_Draw(&data_02093df0, string, tiles, 1, 2, 12);
    Text_WriteMap(&data_02093df0, (u16 *)G2S_GetBG2ScrPtr() + 0x2c0, 1, 15);
    GXS_LoadBGPltt(data_02060934, 0x1e0, 0x20);
    data_ov021_022622e0.unk98 = -(0x100u - data_02093df0.x) / 2;
}
