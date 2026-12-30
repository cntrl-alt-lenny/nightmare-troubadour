typedef struct {
    char pad0[0x4b0];
    int unk4b0;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018c9c(int count) {
    func_02019a88()->unk4b0 += count;
}
