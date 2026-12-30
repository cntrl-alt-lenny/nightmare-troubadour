typedef struct {
    char pad0[0x47c];
    unsigned int unk47c_0 : 4;
    unsigned int unk47c_4 : 8;
    unsigned int unk47c_12 : 4;
    unsigned int unk47c_16 : 16;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018a38(unsigned int value) {
    func_02019a88()->unk47c_12 = value;
}
