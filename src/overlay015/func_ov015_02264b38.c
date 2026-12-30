typedef unsigned char u8;

typedef struct {
    char pad0[0x24];
    char unk24[0x10];
} Unk0226b854;

extern u8 data_ov015_0226b888[];
extern Unk0226b854 data_ov015_0226b854;

extern int func_ov015_02264c50(int id);

int func_ov015_02264b38(int id) {
    u8 *counts = data_ov015_0226b888;
    int i;
    Unk0226b854 *table = &data_ov015_0226b854;

    for (i = 0; id != table->unk24[i] && i < 16; i++) {
    }
    if (i >= 16) {
        i = -1;
    }
    if (i != -1) {
        counts[i]++;
        return i;
    }
    i = func_ov015_02264c50(id);
    counts[i] = 1;
    return i;
}
