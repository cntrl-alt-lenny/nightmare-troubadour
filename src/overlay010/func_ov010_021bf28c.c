typedef struct {
    char pad0[0x20];
    int unk20;
} Unk021b7a04;

int func_ov010_021bf28c(Unk021b7a04 *self, int value) {
    self->unk20 = value;
    return 1;
}
