typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 4;
    u32 unk0_4 : 28;
    int unk4;
    int unk8;
} Unk267C;

typedef struct {
    char pad0[0x267c];
    Unk267C unk267C[4];
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

extern Entry *func_ov000_021bc934(int index);
extern int func_ov000_021bc994(int id);
extern void func_ov000_021be684(int mode, void *entries, int count, int arg3);

void func_ov000_021bde20(int mode, int index, int unused) {
    Unk_0225a858 *state = &data_ov000_0225a858;
    void *entries = func_ov000_021bc934(index);
    int count = func_ov000_021bc994(index);

    func_ov000_021be684(mode, entries, count, 0);
    if (mode != 1) {
        func_ov000_021be684(1, entries, count, 1);
    }
    state->unk267C[index].unk0_0 = mode;
}
