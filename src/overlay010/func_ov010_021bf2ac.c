typedef struct {
    char pad0[0x64];
    char *unk64;
} Unk020059a4;

extern Unk020059a4 data_ov003_021bb224;
extern int func_ov003_021b7af0(Unk020059a4 *self, int arg1);
extern int func_ov003_021b7a7c(Unk020059a4 *self, int arg1);

int func_ov010_021bf2ac(void *arg0, int arg1) {
    func_ov003_021b7af0(&data_ov003_021bb224, -1);
    func_ov003_021b7a7c(&data_ov003_021bb224, arg1);
    return 1;
}
