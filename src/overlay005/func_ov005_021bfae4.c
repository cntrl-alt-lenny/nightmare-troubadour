#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    int unk8;
    int unkc;
    char pad10[0x18];
} TextState;

typedef struct {
    char pad0[0x20];
    int unk20;
    char pad24[4];
    int unk28;
    int unk2c;
    int unk30;
    TextState unk34;
    char *unk5c;
    char pad60[8];
    int unk68;
} UnkStruct;

#define REG_BG2OFS (*(volatile u32 *)0x04000018)

extern TextState data_02093df0;
extern void *G2_GetBG2CharPtr(void);
extern void *G2_GetBG2ScrPtr(void);
extern char *func_02026aac(int index);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov005_021bfae4(UnkStruct *self) {
    char *tiles = (char *)G2_GetBG2CharPtr() + 0x220;
    u16 *map;
    int tile;
    int row;
    int column;

    MI_CpuClearFast(tiles, 0x1000);
    Text_InitArea(&data_02093df0, 64, 2);
    Text_DrawWithOutline(&data_02093df0, func_02026aac(self->unk20), tiles, 1, 2, 12);
    map = G2_GetBG2ScrPtr();
    tile = 0x11;
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 32; column++) {
            *map++ = tile++ | 0x1000;
        }
        tile += 32;
    }
    self->unk28 = data_02093df0.unk8;
    self->unk30 = 0;
    if (self->unk28 > self->unk2c) {
        REG_BG2OFS = 0;
    } else {
        REG_BG2OFS = 0x1ff & (-(self->unk2c - self->unk28) / 2);
    }
    return 1;
}
