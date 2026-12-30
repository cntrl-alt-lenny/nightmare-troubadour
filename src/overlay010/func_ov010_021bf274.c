typedef struct {
    char pad0[0x28];
    int unk28;
} Unk021b7a04;

int func_ov010_021bf274(void *record, int value) {
    Unk021b7a04 *self = record;
    self->unk28 = value;
    return 1;
}
