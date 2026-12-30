typedef struct {
    char pad0[0x18];
    char *unk18;
    int unk1c;
} Unk020059a4;

int func_ov010_021beb04(Unk020059a4 *self, char *value) {
    self->unk18 = value;
    self->unk1c = 1;
    return 1;
}
