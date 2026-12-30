#include "../game/ov000_curve.h"

typedef unsigned char u8;
typedef unsigned short u16;

void func_ov000_021b49ec(Ov000Curve *bar) {
    if (bar->value != 0) {
        bar->value--;
    }
}
