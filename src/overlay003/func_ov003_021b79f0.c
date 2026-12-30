typedef struct {
    char pad0[0x78];
    int unk78;
    int unk7c;
} Unk021b79f0;

int func_ov003_021b79f0(Unk021b79f0 *self, int value) {
    self->unk78 = value;
    self->unk7c = 1;
    return 1;
}
