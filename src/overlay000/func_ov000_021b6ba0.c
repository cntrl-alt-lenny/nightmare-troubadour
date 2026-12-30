#include "game/ov000_shared.h"
#include "game/ov000_curve.h"

void func_ov000_021b6ba0(Ov000Curve *bar) {
    if (bar->value < bar->total - bar->page) {
        bar->value++;
    }
}
