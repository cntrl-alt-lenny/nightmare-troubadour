typedef struct {
    char pad0[0x482];
    char unk482;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_020189a8(void) {
    return func_02019a88()->unk482;
}
