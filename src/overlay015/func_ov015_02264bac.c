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

void func_ov015_02264bac(int id) {
    int slot;
    Unk0226b854 *table = (Unk0226b854 *)data_ov015_0226b854;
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
