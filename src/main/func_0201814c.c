typedef struct {
    unsigned int unk0_0 : 4;
    unsigned int unk0_4 : 28;
    unsigned char pad4[0x14];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[40];
} UnkStruct_02019a88;

typedef struct {
    unsigned short unk0;
    unsigned short unk2;
} UnkStruct_02018270;

extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_02018b28(int index);
extern void func_02018270(int arg0, int arg1, UnkStruct_02018270 *arg2, int *arg3);

void func_0201814c(void) {
    UnkStruct_02019a88 *work = func_02019a88();
    int value = func_02018b28(0);
    UnkStruct_02018270 list[16];
    int count = 0;
    int i;

    func_02018270(value, 1, list, &count);
    for (i = 0; i < 40; i++) {
        work->unk0[i].unk0_0 = 0;
    }
    for (i = 0; i < count; i++) {
        work->unk0[list[i].unk0 - 1].unk0_0 = value;
    }
}
