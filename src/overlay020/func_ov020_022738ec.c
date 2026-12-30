typedef struct {
    char pad0[0xbc4];
    char *unkbc4;
} Unk020059a4;

int func_ov020_022738ec(Unk020059a4 *self, char *value) {
    self->unkbc4 = value;
    return 1;
}
