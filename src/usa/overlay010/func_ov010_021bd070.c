typedef struct {
    char pad0[0x20];
    int unk20;
} Unk021b7a04;

int func_ov010_021bd070(void *record, int value) {
    Unk021b7a04 *self = record;
    self->unk20 = value;
    return 1;
}
