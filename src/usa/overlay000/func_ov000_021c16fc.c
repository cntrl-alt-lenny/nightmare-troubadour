typedef struct {
    char pad0[0x4];
    int unk4;
} Unk_021bb710;

extern int func_02018e88(int arg0);

int func_ov000_021c16fc(Unk_021bb710 *arg0) {
    return func_02018e88(arg0->unk4);
}
