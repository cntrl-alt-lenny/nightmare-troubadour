typedef struct {
    unsigned char pad0[0x488];
    unsigned int unk488;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_0201805c(void) {
    func_02019a88()->unk488 |= 2;
}
