typedef struct {
    char pad0[0x18];
    int unk18;
} Unk021b7a04;

int func_ov010_021bcf30(void *record, int value) {
    Unk021b7a04 *self = record;
    self->unk18 = value;
    return 1;
}
