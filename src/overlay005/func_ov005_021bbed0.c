#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    int unk8;
    int unkc;
    char pad10[0x18];
} TextState;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)

extern u16 *G2S_GetBG3ScrPtr(void);
extern void *G2S_GetBG3CharPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern char *GameText_Get(int id);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern u16 data_02060934[];
extern TextState data_02093df0;

int func_ov005_021bbed0(void *self, int show) {
    char *tiles;

    if (show) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~8) << 8);
        return 1;
    }
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x604;
    REG_DB_BG3OFS = 0x1fc0000;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x600);
    GXS_LoadBGPltt(data_02060934, 0x20, 0x20);
    tiles = (char *)G2S_GetBG3CharPtr() + 0x220;
    MI_CpuClearFast(tiles, 0x480);
    Text_InitArea(&data_02093df0, 18, 2);
    Text_DrawWithOutline(&data_02093df0, GameText_Get(0x1c4), tiles, 1, 1, 12);
    Text_WriteMap(&data_02093df0, G2S_GetBG3ScrPtr(), 0x11, 1);
    return 1;
}
