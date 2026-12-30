#include "../game/scene2d.h"

typedef unsigned int u32;

#define WINDOWS_MASK 0xe000

void func_ov000_021b5d58(int screen, int mode) {
    switch (screen) {
    case 0:
        REG_DISPCNT = (REG_DISPCNT & ~WINDOWS_MASK) | (mode << 13);
        return;
    case 1:
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | (mode << 13);
        return;
    default:
        return;
    }
}
