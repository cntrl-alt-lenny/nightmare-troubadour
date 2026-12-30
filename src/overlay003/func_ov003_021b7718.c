#include "game/ov003_shared.h"

extern void *G2_GetBG2ScrPtr(void);

int func_ov003_021b7718(Ov003_021b7460 *self) {
    u16 *scr = (u16 *)G2_GetBG2ScrPtr();
    int width = self->unk84;
    int tile;
    int y;
    int x;

    if (self->unk8C <= width) {
        width = self->unk8C;
    }
    width = width - self->unk88 + 7;
    if (width < 0) {
        width = 0;
    }
    tile = width / 8 + 0x11;
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 0x20; x++) {
            *scr++ = tile++ | 0x1000;
        }
        tile += 0x20;
    }
    return 1;
}
