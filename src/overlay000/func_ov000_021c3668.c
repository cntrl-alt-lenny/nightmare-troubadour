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

typedef int (*Handler)(Entry *entry);

extern Script data_ov000_0225d1d4;
extern Entry *func_ov000_021c3e48(void);
extern Handler func_ov000_021c36e8(Entry *entry);
extern void func_ov000_021c3e64(int count);
extern void func_ov000_021c2848(void);
extern void func_ov000_021c33a0(void);

void func_ov000_021c3668(void) {
    Script *script = &data_ov000_0225d1d4;
    Entry *entry;

    if (func_ov000_021c3e48() == 0) {
        return;
    }
    if (func_ov000_021c3e48()->unk0 != 0) {
        entry = func_ov000_021c3e48();
        if (func_ov000_021c36e8(entry)(entry)) {
            func_ov000_021c3e64(1);
            script->unk4 = 0;
        }
    }
    func_ov000_021c2848();
    func_ov000_021c33a0();
}
