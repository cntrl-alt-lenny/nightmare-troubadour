typedef struct {
    char pad0[0xc];
    char *unkc;
} Unk020059a4;

int func_ov010_021beb20(Unk020059a4 *self, char *value) {
    self->unkc = value;
    return 1;
}
