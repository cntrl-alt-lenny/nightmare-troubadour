typedef struct {
    char pad0[0xc];
    int unkc;
} Unk021b7a04;

int func_ov004_021bdb38(Unk021b7a04 *self, int value) {
    self->unkc = value;
    return 1;
}
