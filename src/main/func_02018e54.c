typedef struct {
    unsigned char pad0[0x4a4];
    int unk4a4;
    int unk4a8;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018e54(int arg0, int arg1) {
    UnkStruct_02019a88 *work = func_02019a88();

    work->unk4a4 = arg0;
    work->unk4a8 = arg1;
}
