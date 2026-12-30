typedef struct {
    unsigned char pad0[0x10];
    unsigned int unk10_0 : 1;
    unsigned int unk10_1 : 8;
    unsigned int unk10_9 : 23;
    unsigned char pad14[4];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[40];
} UnkStruct_02019a88;

typedef struct {
    unsigned char pad0[0x14];
    unsigned short unk14;
    unsigned char pad16[6];
} UnkStruct_0206130c;

extern UnkStruct_0206130c data_0206130c[];
extern UnkStruct_02019a88 *func_02019a88(void);
extern unsigned int func_02018abc(int index);
extern int func_020191d8(int id);
extern int func_02018ec8(int index, int value);
extern void func_02018bc0(int count);

void func_020184f8(void) {
    UnkStruct_02019a88 *work = func_02019a88();
    int i;

    for (i = 0; i < 40; i++) {
        int id = i + 1;
        UnkStruct_0206130c *entry = &data_0206130c[id - 1];

        if (func_02018abc(id) == 0 && func_020191d8(id) == 0) {
            func_02018ec8(id, entry->unk14);
        }
    }
    for (i = 0; i < 40; i++) {
        work->unk0[i].unk10_1 = 0;
    }
    func_02018bc0(1);
}
