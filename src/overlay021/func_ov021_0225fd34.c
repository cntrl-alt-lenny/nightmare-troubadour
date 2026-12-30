#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState {
    u32 width, height;
    int x, y;
    char pad10[0x24];
} TextState;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    void *unk10[2];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

typedef struct {
    int step;
    int unk4;
    char pad8[0x50];
    int unk58;
    char pad5c[0x34];
    int unk90[2];
    int unk98;
    u16 unk9c[16];
    char padbc[0x118];
    Unk_021c7b80 unk1d4;
    Unk_021c7b80 unk1f4;
} Unk_ov021_022622e0;

extern TextState data_02093df0;
extern Unk_ov021_022622e0 data_ov021_022622e0;
extern char *GameText_Get(int id);

#define REG_DB_BG2CNT (*(volatile u16 *)0x400100c)
#define REG_DB_BG2OFS (*(volatile u32 *)0x4001018)

extern u16 data_02060934[];
extern int G2S_GetBG2CharPtr(void);
extern void *G2S_GetBG2ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);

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
