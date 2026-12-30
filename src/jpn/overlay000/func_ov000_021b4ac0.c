#include "../game/ov000_curve.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int func_ov000_021b4ac0(Ov000Curve *bar) {
    int arrowHeight = bar->arrowHeight;
    int way = bar->height - 2 * arrowHeight - bar->thumbHeight;
    int product = bar->value * way;
    int last = bar->total - bar->page;

    return arrowHeight + bar->y + (product + last / 2) / last;
}
