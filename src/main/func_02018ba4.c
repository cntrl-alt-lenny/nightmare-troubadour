typedef struct {
    unsigned char pad0[0x47e];
    unsigned char unk47e;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

unsigned char func_02018ba4(void) {
    return func_02019a88()->unk47e;
}
