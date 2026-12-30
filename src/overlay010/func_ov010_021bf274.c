typedef struct {
    char pad0[0x28];
    int unk28;
} Unk021b7a04;

int func_ov010_021bf274(Unk021b7a04 *self, int value) {
    self->unk28 = value;
    return 1;
}
