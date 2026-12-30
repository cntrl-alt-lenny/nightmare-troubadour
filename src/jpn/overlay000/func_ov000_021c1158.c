typedef struct {
    char pad0[0x4];
    int unk4;
} Unk_021bb710;

extern int func_020197f4(int arg0);

int func_ov000_021c1158(Unk_021bb710 *arg0) {
    return func_020197f4(arg0->unk4);
}
