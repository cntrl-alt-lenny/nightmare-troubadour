typedef struct {
    char pad0[0x482];
    char unk482;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

int func_02018910(void) {
    return func_02019a88()->unk482 == 0x31;
}
