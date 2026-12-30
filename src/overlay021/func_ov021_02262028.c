typedef struct {
    char pad0[0x18];
    void *unk18;
    void *unk1c;
} Unk_021c7b80;

extern void func_02006d70(void *arg0);

void func_ov021_02262028(Unk_021c7b80 *arg0) {
    if (arg0->unk18 != 0) {
        func_02006d70(arg0->unk18);
    }
    if (arg0->unk1c != 0) {
        func_02006d70(arg0->unk1c);
    }
    arg0->unk18 = 0;
    arg0->unk1c = 0;
}
