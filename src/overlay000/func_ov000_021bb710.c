typedef struct {
    char pad0[0x54];
    void *unk54;
} Unk_021bb710;

extern int func_0203aad4(void *obj, int value);

int func_ov000_021bb710(Unk_021bb710 *arg0, int value) {
    return func_0203aad4(arg0->unk54, value);
}
