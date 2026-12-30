#include "game/ov015_shared.h"

/* Declaring the table as a record changes the address loads for its members. */
extern u8 data_ov015_0226b854[];

void func_ov015_02264bac(int id) {
    int slot;
    Ov015_0226b854 *table = (Ov015_0226b854 *)data_ov015_0226b854;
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
