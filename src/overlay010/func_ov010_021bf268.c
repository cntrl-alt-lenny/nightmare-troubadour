typedef struct {
    char pad0[0x7c];
    int unk7c;
} Unk021b7a04;

int func_ov010_021bf268(Unk021b7a04 *self, int value) {
    self->unk7c = value;
    return 1;
}
