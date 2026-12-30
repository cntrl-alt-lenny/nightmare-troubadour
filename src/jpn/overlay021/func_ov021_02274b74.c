#include <nitro/mi.h>
#include "../game/ov021_shared.h"
#include <nitro/g2.h>
#include "../game/scene2d.h"

extern void *G2S_GetBG2CharPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern TextState data_020924d0;

extern u16 data_0205fc08[];

void func_ov021_02274b74(int arg0) {
    char *tiles;
    char *string;

    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 2;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x20c;
    Text_InitArea(&data_020924d0, 0x20, 2);
    tiles = (char *)G2S_GetBG2CharPtr() + 0x20;
    string = GameText_Get((arg0 != 0 ? 1 : 0) + 0xcf);
    MI_CpuClearFast(tiles, 0x800);
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x600);
    Text_Draw(&data_020924d0, string, tiles, 1, 2, 12);
    Text_WriteMap(&data_020924d0, (u16 *)G2S_GetBG2ScrPtr() + 0x2c0, 1, 15);
    GXS_LoadBGPltt(data_0205fc08, 0x1e0, 0x20);
    data_ov021_02277100.unk98 = -(0x100u - data_020924d0.x) / 2;
}
