typedef struct {
    char pad0[0x78];
    char *unk78;
} Unk020059a4;

char *func_ov003_021b79e8(Unk020059a4 *self) {
    return self->unk78;
}
