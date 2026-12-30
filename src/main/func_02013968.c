typedef struct {
    char pad0[0x4ac];
    int unk4ac;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_02013968(void) {
    return func_02019a88()->unk4ac;
}
