typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 31;
    char pad4[0x10];
} Ov016Entry;

typedef struct {
    char pad0[0x7bc];
    Ov016Entry unk7bc[2];
} Ov016Work;

extern Ov016Work data_ov016_02269080;

void func_ov016_0225f46c(int value) {
    Ov016Work *work = &data_ov016_02269080;
    int i;

    for (i = 0; i < 2; i++) {
        work->unk7bc[i].unk0_0 = value;
    }
}
