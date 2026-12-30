#include "../game/ov000_shared.h"
#include "../game/ov000_curve.h"

void func_ov000_021b4ab4(Ov000Curve *bar) {
    int last;

    bar->value += bar->page;
    last = bar->total - bar->page;
    if (bar->value > last) {
        if (last < 0) {
            last = 0;
        }
        bar->value = last;
    }
}
