typedef struct {
    char pad0[0x70];
    int unk70;
} Unk021b7a04;

int func_ov003_021b5964(void *record, int value) {
    Unk021b7a04 *self = record;
    self->unk70 = value;
    return 1;
}
