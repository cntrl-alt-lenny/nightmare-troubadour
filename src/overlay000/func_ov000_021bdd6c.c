#include "game/ov000_shared.h"

void func_ov000_021bdd6c(Ov000_021bb7a0 *items, int count) {
    int i;

    for (i = 0; i < count; i++) {
        items[i] = items[i + 1];
    }
}
