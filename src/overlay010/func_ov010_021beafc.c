typedef struct {
    char pad0[0x18];
    char *unk18;
} Unk020059a4;

char *func_ov010_021beafc(Unk020059a4 *self) {
    return self->unk18;
}
