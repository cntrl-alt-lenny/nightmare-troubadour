#include "../game/ov007_shared.h"
#include "../game/scene2d.h"

typedef unsigned int u32;

int func_ov007_021b4efc(Ov007_021b8ecc *arg0, int show) {
    arg0->unk164 = show;
    if (arg0->unk164) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DISPCNT & ~0x1f00;

        REG_DISPCNT = rest | ((planes | 0x8) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DISPCNT & ~0x1f00;

        REG_DISPCNT = rest | ((planes & ~0x8) << 8);
    }
    return 1;
}
