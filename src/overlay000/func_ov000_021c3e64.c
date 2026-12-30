typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Entry;

typedef struct {
    Entry *unk0;
    int unk4;
    int unk8;
} Script;

extern Script data_ov000_0225d1d4;

void func_ov000_021c3e64(int count) {
    data_ov000_0225d1d4.unk8 += count;
}
