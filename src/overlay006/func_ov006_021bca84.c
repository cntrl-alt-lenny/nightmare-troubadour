typedef struct {
    char pad0[0x50];
    int unk50;
    void *unk54;
    void *unk58;
    char pad5C[0x18];
    int unk74;
} UnkStruct;

extern int func_ov006_021bc9d8(UnkStruct *self, void *node, int b, int c);

int func_ov006_021bca84(UnkStruct *self, int arg) {
    self->unk74 = 0;
    func_ov006_021bc9d8(self, self->unk50 == 0 ? self->unk54 : self->unk58, arg, 0);
    return self->unk74;
}
