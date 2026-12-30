#include "game/ov006_shared.h"

typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

int func_ov006_021beb94(Ov006_021c03f4 *self, int show) {
    self->unkc = show;
    if (self->unkc) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0x8) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0x8) << 8);
    }
    return 1;
}
