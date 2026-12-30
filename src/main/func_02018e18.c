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

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018e18(int id, int x, int y) {
    UnkStruct_02019a88 *system = func_02019a88();
    UnkEntry_02019a88 *entry = &system->unk0[id - 1];

    if (id == 0) {
        system->unk49c = x;
        system->unk4a0 = y;
    } else {
        entry->unk4 = x;
        entry->unk8 = y;
    }
}
