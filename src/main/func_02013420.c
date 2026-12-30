typedef struct {
    int unk0;
    char pad4[0xc];
    unsigned int unk10_0 : 8;
    unsigned int unk10_8 : 16;
    unsigned int unk10_24 : 8;
} UnkStruct_02019a88_3c0;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_02019a88_3c0 unk3c0;
    char pad3d4[0xdc];
    int unk4b0;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_ov000_021c3fe0(int row, int column);
extern void func_02018c14(int arg0);

void func_02013420(void) {
    UnkStruct_02019a88 *work = func_02019a88();
    UnkStruct_02019a88_3c0 *sub = &work->unk3c0;

    sub->unk0 = func_ov000_021c3fe0(work->unk4b0 + 1, sub->unk10_8);
    func_02018c14(1);
}
