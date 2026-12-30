typedef struct {
    char pad0[0x1c];
    int unk1c;
} Unk021b7a04;

int func_ov005_021bfd48(Unk021b7a04 *self, int value) {
    self->unk1c = value;
    return 1;
}
