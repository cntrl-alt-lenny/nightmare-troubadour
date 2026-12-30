typedef struct {
    char pad0[0x58];
    char *unk58;
} Unk020059a4;

char *func_ov000_021ba390(Unk020059a4 *self) {
    return self->unk58;
}
