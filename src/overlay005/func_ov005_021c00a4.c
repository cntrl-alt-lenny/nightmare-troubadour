typedef struct {
    void *unk0;
    char pad4[0x10];
    int unk14;
} Unk021c00a4;

extern void func_0201efbc(void *ptr);
extern int func_ov005_021bfcd8(Unk021c00a4 *arg0, int arg1);
extern void func_ov003_021b7a10(void *, int);
extern void func_ov003_021b7e18(void *);
extern char data_ov003_021bb224[];

int func_ov005_021c00a4(Unk021c00a4 *arg0) {
    if (arg0->unk0) {
        func_0201efbc(arg0->unk0);
        arg0->unk0 = 0;
    }
    func_ov005_021bfcd8(arg0, 0);
    if (arg0->unk14) {
        func_ov003_021b7a10(data_ov003_021bb224, 0);
        func_ov003_021b7e18(data_ov003_021bb224);
    }
    return 1;
}
