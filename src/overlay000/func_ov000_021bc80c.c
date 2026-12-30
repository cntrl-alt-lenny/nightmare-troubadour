typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

extern Entry *func_ov000_021bc934(int id);
extern int func_ov000_021bc994(int id);

Entry *func_ov000_021bc80c(int id, int card) {
    Entry *entries = func_ov000_021bc934(id);
    int count = func_ov000_021bc994(id);
    int i;

    for (i = 0; i < count; i++) {
        if (card == entries[i].unk0) {
            return &entries[i];
        }
    }
    return 0;
}
