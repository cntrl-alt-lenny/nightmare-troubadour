typedef struct {
    char pad0[0x48c];
    int unk48c;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02019a28(int place) {
    func_02019a88()->unk48c |= 1 << (place - 1);
}
