typedef struct {
    char pad0[0x60];
    int unk60;
    char pad64[0x74];
    int unkd8;
} Unk021b7af0;

int func_ov003_021b7af0(Unk021b7af0 *self, int value) {
    self->unkd8 = value;
    self->unk60 = value >= 0;
    return 1;
}
