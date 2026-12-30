typedef struct {
    int unk0;
    int unk4;
    unsigned int unk8_0 : 4;
    unsigned int unk8_4 : 28;
    unsigned int unkC;
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
} UnkStruct_020180a8;

typedef struct {
    unsigned char pad0[0x494];
    unsigned int unk494_0 : 19;
    unsigned int unk494_19 : 1;
    unsigned int unk494_20 : 12;
    unsigned char pad498[0x14];
    int unk4ac;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned char func_02018ba4(void);
extern unsigned int func_020180a8(UnkStruct_020180a8 *arg0);

int func_02013d9c(UnkStruct_020180a8 *arg0) {
    UnkStruct_02019a88 *work = func_02019a88();
    int kind;

    if (arg0->unk10_8 == 0 && work->unk4ac == 0 && func_02018ba4() == 0xff && work->unk494_19 == 0) {
        kind = func_020180a8(arg0);
        if (kind == 2 || kind == 9 || kind == 11) {
            arg0->unkC |= 0x40000;
            return 1;
        }
    }
    return 0;
}
