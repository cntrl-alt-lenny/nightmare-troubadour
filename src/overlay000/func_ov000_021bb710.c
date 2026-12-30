typedef struct {
    char pad0[0x54];
    int unk54;
} Unk_021bb710;

extern int func_0203aad4(int arg0);

int func_ov000_021bb710(Unk_021bb710 *arg0) {
    return func_0203aad4(arg0->unk54);
}
