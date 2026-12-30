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
extern void func_ov000_021c3f34(int arg0);

int func_ov000_021c389c(Entry *entry) {
    data_ov000_0225d1d4.unk8 = 0;
    func_ov000_021c3f34(entry->unk4);
    return 0;
}
