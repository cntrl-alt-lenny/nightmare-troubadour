typedef struct {
    int unk0;
    int unk4;
    unsigned int unk8_0 : 4;
    unsigned int unk8_4 : 28;
} UnkStruct_020180a8;

extern void *func_02019a88(void);

unsigned int func_020180a8(UnkStruct_020180a8 *arg0) {
    func_02019a88();
    return arg0->unk8_0;
}
