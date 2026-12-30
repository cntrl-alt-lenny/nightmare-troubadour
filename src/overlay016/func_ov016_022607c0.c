typedef unsigned int u32;

typedef struct {
    char pad0[0x897];
    signed char unk897;
    u32 unk898_0 : 8;
    u32 unk898_8 : 8;
    u32 unk898_16 : 2;
    u32 unk898_18 : 14;
} Ov016Work;

extern Ov016Work data_ov016_02269080;

void func_ov016_022607c0(void) {
    Ov016Work *work = &data_ov016_02269080;

    work->unk898_8 = 0xff;
    switch (work->unk897) {
    case 0:
        work->unk898_16 = 2;
        break;
    case 3:
        work->unk898_16 = 1;
        break;
    }
}
