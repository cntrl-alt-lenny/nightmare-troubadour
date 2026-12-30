#include "../game/ov003_shared.h"
#include "../game/scene2d.h"

int func_ov003_021b5970(Ov003_021bb224 *self, int show) {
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
