typedef struct {
    char pad0[0x24];
    int unk24;
} Unk021b7a04;

int func_ov010_021bf280(Unk021b7a04 *self, int value) {
    self->unk24 = value;
    return 1;
}
