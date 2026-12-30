typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    char pad10[8];
    int unk18;
    char pad1c[0x3d];
    char unk59;
} Unk02030230;

void func_02030230(Unk02030230 *p, int a, int flags) {
    if (p == 0) {
        return;
    }
    p->unk0 = 0;
    p->unk59 = 2;
    if (p->unk18 == 0xffff || (flags & 0x8000)) {
        p->unk59 = 1;
    }
    p->unkc = flags;
    p->unk4 = a;
}
