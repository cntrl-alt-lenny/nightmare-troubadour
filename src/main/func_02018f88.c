typedef struct {
    int unk0;
    int unk4;
    short unk8;
    unsigned short unkA;
    char padC[0xc];
} UnkEntry_02019a88;

typedef struct {
    char pad0[4];
    UnkEntry_02019a88 unk4[48];
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018f88(int id, int value) {
    func_02019a88()->unk4[id - 1].unkA = value;
}
