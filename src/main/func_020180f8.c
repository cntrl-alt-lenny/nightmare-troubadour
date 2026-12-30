typedef struct {
    char pad0[0x490];
    int unk490;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_020180f8(void) {
    return func_02019a88()->unk490;
}
