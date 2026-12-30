typedef struct {
    char pad0[0x28];
    char *unk28;
} Unk020059a4;

char *func_020059d0(Unk020059a4 *self) {
    return self->unk28;
}
