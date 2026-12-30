#include "game/ov008_shared.h"

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

int func_ov008_021b6980(Ov008_021b6980 *arg0, int show) {
    arg0->unk14 = show;
    if (arg0->unk14) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes | 0x1) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes & ~0x1) << 8);
    }
    return 1;
}
