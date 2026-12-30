typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x24];
    char unk24[0x10];
    u8 unk34[0x10];
    u32 unk44_0 : 5;
    u32 unk44_5 : 27;
} Unk0226b854;

extern u8 data_ov015_0226b854[];
extern void func_ov015_02264cd4(int slot, int id);

static inline int FindSlot(Unk0226b854 *table, int id) {
    int i;

    for (i = 0; id != table->unk24[i] && i < 16; i++) {
    }
    if (i >= 16) {
        i = -1;
    }
    return i;
}

int func_ov015_02264c50(int id) {
    Unk0226b854 *table = (Unk0226b854 *)data_ov015_0226b854;
    char *ids = table->unk24;
    int slot = FindSlot(table, -1);

    ids[slot] = id;
    func_ov015_02264cd4(slot, id);
    table->unk44_0++;
    return slot;
}
