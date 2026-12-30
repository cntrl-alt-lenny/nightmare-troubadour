typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC[3];
} Unk_021c798c;

extern void func_02006d70(void *arg0);

void func_ov019_0225fb00(Unk_021c798c *arg0) {
    int i;

    if (arg0->unk0 != 0) {
        func_02006d70(arg0->unk0);
    }
    arg0->unk0 = 0;
    if (arg0->unk4 != 0) {
        func_02006d70(arg0->unk4);
    }
    arg0->unk4 = 0;
    if (arg0->unk8 != 0) {
        func_02006d70(arg0->unk8);
    }
    arg0->unk8 = 0;
    for (i = 0; i < 3; i++) {
        if (arg0->unkC[i] != 0) {
            func_02006d70(arg0->unkC[i]);
        }
        arg0->unkC[i] = 0;
    }
}
