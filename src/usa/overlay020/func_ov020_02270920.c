#include "../game/ov020_shared.h"

int func_ov020_02270920(Ov020Entries *view) {
    int i;

    for (i = 0; i < 8; i++) {
        view->entries[i].unk0 = -1;
    }
    return 1;
}
