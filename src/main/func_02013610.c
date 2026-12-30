typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
} UnkStruct_02019a88_3c0;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_02019a88_3c0 unk3c0;
    char pad3d0[0xc4];
    unsigned int unk494_0 : 23;
    unsigned int unk494_23 : 1;
    unsigned int unk494_24 : 8;
    char pad498[0x14];
    int unk4ac;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02013610(void) {
    UnkStruct_02019a88 *work = func_02019a88();
    UnkStruct_02019a88_3c0 *sub = &work->unk3c0;

    if (sub->unk4 == 1) {
        sub->unk4 = 1;
        if (work->unk494_23 == 0) {
            work->unk4ac = 1;
            work->unk494_23 = 0;
        }
    } else {
        sub->unkc = 0;
        work->unk4ac = 0;
        work->unk494_23 = 0;
    }
}
