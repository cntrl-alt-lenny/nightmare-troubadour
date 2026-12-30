typedef struct {
    char pad0[0x90];
    void *unk90;
    void *unk94;
} Unk_021c7b80;

extern void func_02006d70(void *arg0);

void func_ov019_0225fd68(Unk_021c7b80 *arg0) {
    if (arg0->unk90 != 0) {
        func_02006d70(arg0->unk90);
    }
    if (arg0->unk94 != 0) {
        func_02006d70(arg0->unk94);
    }
    arg0->unk90 = 0;
    arg0->unk94 = 0;
}
