typedef struct {
    unsigned int unk0_0 : 4;
    unsigned int unk0_4 : 28;
    char pad4[0xc];
    unsigned int unk10_0 : 1;
    unsigned int unk10_1 : 8;
    unsigned int unk10_9 : 23;
    char pad14[4];
} UnkEntry_02019a88;

typedef struct {
    UnkEntry_02019a88 unk0[47];
    char pad468[0x14];
    unsigned int unk47c_0 : 4;
    unsigned int unk47c_4 : 8;
    unsigned int unk47c_12 : 4;
    unsigned int unk47c_16 : 16;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

unsigned int func_02018b28(int index) {
    UnkStruct_02019a88 *work = func_02019a88();
    UnkEntry_02019a88 *entry = &work->unk0[index - 1];

    if (index != 0) {
        return entry->unk0_0;
    } else {
        return work->unk47c_0;
    }
}
