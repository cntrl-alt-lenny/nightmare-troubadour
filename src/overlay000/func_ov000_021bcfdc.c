typedef unsigned int u32;

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

typedef struct {
    char pad0[0x1528];
    Entry unk1528[0x424];
    char pad25B8[0x118];
    int unk26D0;
    int unk26D4;
    u32 unk26D8_0 : 1;
    u32 unk26D8_1 : 1;
    u32 unk26D8_2 : 1;
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

extern Entry *func_ov000_021bc934(int id);
extern int func_ov000_021bc994(int id);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern int func_ov000_021bdeac(int arg0, int arg1, Entry *src, Entry *dst, int count);
extern void func_ov000_021bc8dc(int id, int count);

void func_ov000_021bcfdc(int id, int arg1, int arg2, int arg3) {
    Unk_0225a858 *state = &data_ov000_0225a858;
    Entry *entries = func_ov000_021bc934(id);
    int count = func_ov000_021bc994(id);

    if (arg3 == 0) {
        state->unk26D4 = func_ov000_021bc994(id);
        Copy32(entries, state->unk1528, func_ov000_021bc994(id) * sizeof(Entry));
        state->unk26D0 = id;
        state->unk26D8_0 = 1;
    }
    func_ov000_021bc8dc(id, func_ov000_021bdeac(arg1, arg2, entries, entries, count));
}
