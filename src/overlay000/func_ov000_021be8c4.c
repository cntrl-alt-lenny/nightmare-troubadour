#include "game/ov000_shared.h"

void func_ov000_021be8c4(int index) {
    Ov000_021be924 *entry = func_ov000_021be924(index);
    int i;

    entry->unk0_4 = 0;
    entry->unk0_7 = 0;
    entry->unk0_0 = 0;
    for (i = 0; i < 4; i++) {
        entry->unk4[i] = 0;
    }
}
