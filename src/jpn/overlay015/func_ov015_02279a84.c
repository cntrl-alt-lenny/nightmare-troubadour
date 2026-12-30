#include "../game/ov015_shared.h"

extern void func_ov015_02279b08(int slot, int id);

static inline int FindSlot(Ov015_0226b854 *table, int id) {
    int i;

    for (i = 0; id != table->unk24[i] && i < 16; i++) {
    }
    if (i >= 16) {
        i = -1;
    }
    return i;
}

int func_ov015_02279a84(int id) {
    /* A record symbol changes the loads of the table address here. */
    Ov015_0226b854 *table = Ov015_GetTextTable();
    char *ids = table->unk24;
    int slot = FindSlot(table, -1);

    ids[slot] = id;
    func_ov015_02279b08(slot, id);
    table->unk44_0++;
    return slot;
}
