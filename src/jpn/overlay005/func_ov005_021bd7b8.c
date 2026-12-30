#include "../game/ov005_shared.h"
#include <nitro/mi.h>
#include "../game/text.h"
#include <nitro/g2.h>
#include "../game/scene2d.h"

extern TextState data_020924d0;
extern void *G2_GetBG2CharPtr(void);
extern char *func_020268bc(int index);

int func_ov005_021bd7b8(Ov005_021c0ef4 *self) {
    char *tiles = (char *)G2_GetBG2CharPtr() + 0x220;
    u16 *map;
    int tile;
    int row;
    int column;

    MI_CpuClearFast(tiles, 0x1000);
    Text_InitArea(&data_020924d0, 64, 2);
    Text_DrawWithOutline(&data_020924d0, func_020268bc(self->unk20), tiles, 1, 2, 12);
    map = G2_GetBG2ScrPtr();
    tile = 0x11;
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 32; column++) {
            *map++ = tile++ | 0x1000;
        }
        tile += 32;
    }
    self->unk28 = data_020924d0.x;
    self->unk30 = 0;
    if (self->unk28 > self->unk2c) {
        REG_BG2OFS = 0;
    } else {
        REG_BG2OFS = 0x1ff & (-(self->unk2c - self->unk28) / 2);
    }
    return 1;
}
