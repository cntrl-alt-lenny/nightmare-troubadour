typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
    int unk14;
    int unk18;
} UnkStruct_020138e4;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_020138e4 unk3c0;
    char pad3dc[0x488 - 0x3dc];
    unsigned int unk488_0 : 1;
    unsigned int unk488_1 : 31;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_02013cec(UnkStruct_020138e4 *a);

int func_020138e4(UnkStruct_020138e4 *a) {
    UnkStruct_02019a88 *work = func_02019a88();

    Copy32(&work->unk3c0, a, sizeof(*a));
    work->unk488_0 = 1;
    func_02013cec(a);
    work->unk488_0 = 0;
    if (a->unk10_8 != 0 || a->unkc != 0) {
        return 1;
    }
    return 0;
}
