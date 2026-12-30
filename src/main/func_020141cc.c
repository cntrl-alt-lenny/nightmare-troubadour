typedef struct {
    unsigned char pad0[0x3c4];
    int unk3c4;
    unsigned char pad3c8[0xba];
    unsigned char unk482;
    unsigned char pad483[0x11];
    unsigned int unk494_0 : 14;
    unsigned int unk494_14 : 2;
    unsigned int unk494_16 : 1;
    unsigned int unk494_17 : 15;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_020141cc(void) {
    UnkStruct_02019a88 *work = func_02019a88();

    work->unk3c4 = 0;
    work->unk482 = 0;
    work->unk494_14 = 0;
    work->unk494_16 = 0;
}
