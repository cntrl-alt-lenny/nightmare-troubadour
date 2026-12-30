#include "../game/ov015_shared.h"

void func_ov015_0227bbc0(int id) {
    int slot;
    /* A record symbol changes the loads of the table address here. */
    Ov015_0226b854 *table = Ov015_GetTextTable();
    char *ids = table->unk24;
    u8 *counts = table->unk34;

    for (slot = 0; id != table->unk24[slot] && slot < 16; slot++) {
    }
    if (slot >= 16) {
        slot = -1;
    }
    if (slot == -1) {
        return;
    }
    if (counts[slot] == 1) {
        ids[slot] = -1;
        table->unk44_0--;
    }
    counts[slot]--;
}
