typedef struct {
    char pad0[0x18];
    int unk18;
} Unk021b7a04;

int func_ov010_021bf35c(Unk021b7a04 *self, int value) {
    self->unk18 = value;
    return 1;
}
