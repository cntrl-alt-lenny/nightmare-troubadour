#include "game/ov000_shared.h"

void func_ov000_021b6b34(Ov000_02279324 *bar) {
    if (bar->value > bar->page) {
        bar->value -= bar->page;
    } else {
        bar->value = 0;
    }
}
