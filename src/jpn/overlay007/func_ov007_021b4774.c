#include "../game/ov007_shared.h"
#include "../game/scene2d.h"

typedef unsigned int u32;

int func_ov007_021b4774(Ov007_021b8e90 *arg0, int show) {
    arg0->unkC = show;
    if (arg0->unkC) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes | 0x8) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes & ~0x8) << 8);
    }
    return 1;
}
