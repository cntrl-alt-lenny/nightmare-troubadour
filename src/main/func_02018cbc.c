typedef struct {
    char pad0[0x4b4];
    int unk4b4;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_02018cbc(void) {
    return 1 << func_02019a88()->unk4b4;
}
