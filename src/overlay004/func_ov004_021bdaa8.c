typedef struct {
    void *unk0;
} UnkStruct;

extern void func_0201efbc(void *);
extern void func_ov004_021bd2c4(UnkStruct *);

int func_ov004_021bdaa8(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    func_ov004_021bd2c4(self);
    return 1;
}
