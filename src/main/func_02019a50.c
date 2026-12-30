typedef struct {
    char pad0[0x48c];
    int unk48c;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02019a50(void) {
    func_02019a88()->unk48c = 0;
}
