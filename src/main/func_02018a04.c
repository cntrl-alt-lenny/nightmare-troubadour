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
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_02018a04(int id, int result) {
    UnkEntry_02019a88 *entry = &func_02019a88()->unk0[id - 1];

    return entry->unk14[result];
}
