typedef struct {
    void *unk0;
} UnkStruct;

extern int func_0201efbc(void *);
extern int func_ov004_021bd2c4(void *self);

int func_ov004_021bdaa8(UnkStruct *self) {
    if (self->unk0 != 0) {
        func_0201efbc(self->unk0);
        self->unk0 = 0;
    }
    func_ov004_021bd2c4(self);
    return 1;
}
