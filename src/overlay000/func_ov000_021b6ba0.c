#include "game/ov000_shared.h"

void func_ov000_021b6ba0(Ov000_02279324 *bar) {
    if (bar->value < bar->total - bar->page) {
        bar->value++;
    }
}
