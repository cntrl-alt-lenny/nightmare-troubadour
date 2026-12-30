#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

void func_ov000_021b4a94(Ov000Curve *bar) {
    if (bar->value > bar->page) {
        bar->value -= bar->page;
    } else {
        bar->value = 0;
    }
}
