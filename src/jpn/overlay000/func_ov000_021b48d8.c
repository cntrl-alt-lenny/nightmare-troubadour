#include "../game/ov000_curve.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int func_ov000_021b48d8(Ov000Curve *bar, u32 x, u32 y) {
    int thumbY = func_ov000_021b4ac0(bar);

    if (x >= bar->x && x < bar->x + bar->width && y >= bar->y && y < bar->y + bar->height) {
        if (y < bar->y + bar->arrowHeight) {
            return 1;
        }
        if ((int)y < thumbY) {
            return 2;
        }
        if ((int)y < thumbY + bar->thumbHeight) {
            return 3;
        }
        if (y < bar->y + bar->height - bar->arrowHeight) {
            return 4;
        }
        return 5;
    }
    return -1;
}
