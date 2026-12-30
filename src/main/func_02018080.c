typedef struct {
    unsigned char pad0[0x4b4];
    int unk4b4;
    int unk4b8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018080(int arg0, int arg1) {
    UnkStruct_02019a88 *work = func_02019a88();

    work->unk4b4 = arg0;
    work->unk4b8 = arg1;
}
