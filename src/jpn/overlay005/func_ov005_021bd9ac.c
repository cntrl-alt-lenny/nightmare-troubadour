#include "../game/ov005_shared.h"
#include "../game/scene2d.h"

int func_ov005_021bd9ac(Ov005_021c0ef4 *self, int show) {
    self->unk70 = show;
    if (self->unk70) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0xc) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0xc) << 8);
    }
    return 1;
}
