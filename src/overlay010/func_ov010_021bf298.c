typedef struct {
    char pad0[0x64];
    char *unk64;
} Unk020059a4;

extern Unk020059a4 data_ov003_021bb224;
extern char *func_ov003_021b7a74(Unk020059a4 *self);

char *func_ov010_021bf298(void *self) {
    return func_ov003_021b7a74(&data_ov003_021bb224);
}
