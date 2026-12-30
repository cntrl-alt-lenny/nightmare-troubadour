#include "game/ov003_shared.h"

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

int func_ov003_021b7a10(Ov003_021bb224 *self, int show) {
    self->unk68 = show;
    if (self->unk68) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0xc) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0xc) << 8);
    }
    return 1;
}
