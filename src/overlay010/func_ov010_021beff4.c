#include "game/memory_clear.h"
#include "game/scene2d.h"

#define REG_BG2OFS (*(volatile u32 *)0x04000018)

typedef struct {
    char pad0[0x1c];
    int unk1c;
    char pad20[0xc];
    int unk2c;
    int unk30;
    int unk34;
} UnkStruct;

extern TextState data_02093df0;
extern void *G2_GetBG2CharPtr(void);
extern void *G2_GetBG2ScrPtr(void);
extern char *func_02026aac(int index);
extern char *GameText_Get(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov010_021beff4(UnkStruct *self) {
    char *tiles;
    char *string;
    u16 *map;
    int tile, row, column;

    MI_CpuClearFast(tiles = (char *)G2_GetBG2CharPtr() + 0x220, 0x1000);
    Text_InitArea(&data_02093df0, 0x40, 2);
    string = self->unk1c > 0 ? func_02026aac(self->unk1c) : GameText_Get(0x1cd);
    Text_DrawWithOutline(&data_02093df0, string, tiles, 1, 2, 12);
    map = G2_GetBG2ScrPtr();
    tile = 0x11;
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 0x20; column++) {
            *map++ = tile++ | 0x1000;
        }
        tile += 0x20;
    }
    self->unk2c = data_02093df0.x;
    self->unk34 = 0;
    if (self->unk2c > self->unk30) {
        REG_BG2OFS = 0;
    } else {
        REG_BG2OFS = -(self->unk30 - self->unk2c) / 2 & 0x1ff;
    }
    return 1;
}
