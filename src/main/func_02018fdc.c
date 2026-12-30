typedef struct {
    int unk0;
    int unk4;
    int unk8;
    short unkC;
    unsigned short unkE;
    unsigned int unk10_0 : 1;
    unsigned int unk10_1 : 31;
    unsigned char unk14[4];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[48];
    char pad480[0x1c];
    int unk49c;
    int unk4a0;
} UnkStruct_02019a88;

typedef struct {
    char pad0[0xa];
    unsigned short unka;
    char padc[0xa];
    unsigned short unk16;
    unsigned short unk18;
    char pad1a[2];
} UnkStruct_0206130c;

extern UnkStruct_02019a88 *func_02019a88(void);
extern UnkStruct_0206130c data_0206130c[];

void func_02018fdc(int id, int amount) {
    UnkStruct_02019a88 *system = func_02019a88();
    UnkStruct_0206130c *info = &data_0206130c[id - 1];
    UnkEntry_02019a88 *entry = &system->unk0[id - 1];
    int value = entry->unkC + amount;

    if (value < 0) {
        entry->unkC = 0;
        return;
    }
    entry->unkC = value;
    if (entry->unkC > info->unka) {
        entry->unkC = info->unka;
    }
}
