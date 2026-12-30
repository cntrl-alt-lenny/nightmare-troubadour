typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} Unk_ov021_0225f894;

extern void func_02006d70(void *arg0);

void func_ov021_0225f894(Unk_ov021_0225f894 *arg0) {
    if (arg0->unk0 != 0) {
        func_02006d70(arg0->unk0);
    }
    if (arg0->unk4 != 0) {
        func_02006d70(arg0->unk4);
    }
    if (arg0->unk8 != 0) {
        func_02006d70(arg0->unk8);
    }
    arg0->unk0 = 0;
    arg0->unk4 = 0;
    arg0->unk8 = 0;
}
