#include "game/ov010_shared.h"

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

int func_ov010_021bc54c(Ov010_021bbeb0 *arg0, int show) {
    arg0->unk34 = show;
    if (arg0->unk34) {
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
