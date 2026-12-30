#include "game/ov000_shared.h"

void func_ov000_021b6b54(Ov000_02279324 *bar) {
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
