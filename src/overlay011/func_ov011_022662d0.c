typedef struct {
    char pad0[0x64];
    char *unk64;
} Unk020059a4;

extern Unk020059a4 data_ov011_0227b3cc;
extern char *func_ov000_021b6458(Unk020059a4 *self);

char *func_ov011_022662d0(void) {
    return func_ov000_021b6458(&data_ov011_0227b3cc);
}
