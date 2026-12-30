typedef struct {
    char pad0[0x70];
    char *unk70;
} Unk020059a4;

char *func_020483a4(Unk020059a4 *self) {
    return self->unk70;
}
