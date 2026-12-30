#include "../game/ov006_shared.h"
#include "../game/scene2d.h"

typedef unsigned int u32;

int func_ov006_021ba854(Ov006_021bb7dc *arg0, int show) {
    arg0->unk48 = show;
    if (arg0->unk48) {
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
