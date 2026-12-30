typedef struct {
    char pad0[0x64];
    char *unk64;
} Unk020059a4;

char *func_ov003_021b7a74(Unk020059a4 *self) {
    return self->unk64;
}
