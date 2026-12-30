#include "../game/ov004_shared.h"
#include "../game/ov000_core.h"

extern const u16 data_ov004_021bba04[];

int func_ov004_021b9d30(Ov004_021bb7d0 *self) {
    u16 colors[16];
    int t;
    int i;

    t = self->unk1C;
    if (t > 30) {
        t = 60 - t;
    }
    for (i = 0; i < 16; i++) {
        int r = data_ov004_021bba04[i] & 0x1f;
        int g = (data_ov004_021bba04[i] >> 5) & 0x1f;
        int b = (data_ov004_021bba04[i] >> 10) & 0x1f;

        int newR = (r * t + (r + 0x5d) / 4 * (30 - t)) / 30;
        int newG = (g * t + (g + 0x5d) / 4 * (30 - t)) / 30;
        int newB = (b * t + (b + 0x5d) / 4 * (30 - t)) / 30;

        colors[i] = (newR & 0x1f) | ((u16)((newB & 0x1f) << 10) | ((newG & 0x1f) << 5));
    }
    for (i = 0; i < 16; i++) {
        DB_OBJ_PALETTE(1)[i] = colors[i];
    }
    self->unk1C++;
    if (self->unk1C >= 60) {
        self->unk1C = 0;
    }
    return 1;
}
