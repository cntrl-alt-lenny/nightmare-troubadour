typedef struct {
    int unk0;
    char pad4[0x24];
} Ov020Entry;

typedef struct {
    char pad0[0x34];
    Ov020Entry entries[8];
} Ov020Entries;

int func_ov020_02272c94(Ov020Entries *view) {
    int i;

    for (i = 0; i < 8; i++) {
        view->entries[i].unk0 = -1;
    }
    return 1;
}
