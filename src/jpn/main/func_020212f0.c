#include "../game/scene2d.h"
typedef unsigned int u32;

int func_020212f0(void) {
    u32 mode = (REG_DISPCNT & 0x1f00) >> 8;

    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((mode & ~1) << 8);
    return 1;
}
