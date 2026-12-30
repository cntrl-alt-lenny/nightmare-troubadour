#include "../game/ov010_shared.h"
#include "../game/scene2d.h"

int func_ov010_021bcfe8(Ov010_021bf204 *self, int show) {
    self->unk78 = show;
    if (self->unk78) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0xc) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0xc) << 8);
    }
    return 1;
}
