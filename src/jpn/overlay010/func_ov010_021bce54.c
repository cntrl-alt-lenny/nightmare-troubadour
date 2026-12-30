typedef struct {
    char pad0[0x24];
    int unk24;
} Unk021b7a04;

int func_ov010_021bce54(void *record, int value) {
    Unk021b7a04 *self = record;
    self->unk24 = value;
    return 1;
}
