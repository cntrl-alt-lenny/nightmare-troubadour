#include "../game/ov015_shared.h"

extern u8 data_ov015_022826f8[];

extern int func_ov015_0227bc64(int id);

int func_ov015_0227bb4c(int id) {
    u8 *counts = data_ov015_022826f8;
    int i;
    Ov015_0226b854 *table = Ov015_GetTextTable();

    for (i = 0; id != table->unk24[i] && i < 16; i++) {
    }
    if (i >= 16) {
        i = -1;
    }
    if (i != -1) {
        counts[i]++;
        return i;
    }
    i = func_ov015_0227bc64(id);
    counts[i] = 1;
    return i;
}
