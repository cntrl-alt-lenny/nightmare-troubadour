typedef struct {
    unsigned char pad0[0x10];
    unsigned int unk10_0 : 1;
    unsigned int unk10_1 : 8;
    unsigned int unk10_9 : 23;
    unsigned char pad14[4];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[40];
    unsigned char pad3c0[0xbc];
    unsigned int unk47c_0 : 4;
    unsigned int unk47c_4 : 8;
    unsigned int unk47c_12 : 20;
} UnkStruct_02019a88;

typedef struct {
    unsigned char pad0[0xc];
    unsigned short unkC;
    unsigned char padE[0xe];
} UnkStruct_0206130c;

extern UnkStruct_0206130c data_0206130c[];
extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_02018abc(int index);
extern int func_02018ae8(void);
extern unsigned int func_02018b18(void);
extern void func_02018fdc(int id, int amount);
extern void func_02018f88(int id, int value);

void func_020187f8(int id) {
    UnkStruct_02019a88 *work = func_02019a88();
    UnkStruct_0206130c *info = &data_0206130c[id - 1];
    UnkEntry_02019a88 *entry = &work->unk0[id - 1];
    int bonus = 0;

    switch (func_02018abc(id)) {
    case 0:
        bonus = 50;
        break;
    case 1:
        bonus = 25;
        break;
    }
    func_02018fdc(id, info->unkC + bonus + func_02018ae8() + func_02018b18());
    func_02018f88(id, 0);
    work->unk47c_4 = id;
    entry->unk10_1++;
}
