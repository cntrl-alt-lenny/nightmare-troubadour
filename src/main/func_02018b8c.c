typedef struct {
    char pad0[0x47e];
    char unk47e;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_02018b8c(int a) {
    func_02019a88()->unk47e = a;
}
