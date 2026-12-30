typedef struct {
    char pad0[8];
    int unk8[4];
    int unk18[8];
    void *unk38[8];
} Unk020313ac;

extern int *data_021ac2ac;
extern void **data_021ac2a8;
extern short data_02093678;
extern int *data_021ac2a4;

void func_020313ac(Unk020313ac *p) {
    data_021ac2ac = p->unk18;
    data_021ac2a8 = p->unk38;
    p->unk18[0] = 0xffff;
    *data_021ac2a8 = 0;
    data_02093678 = 0;
    data_021ac2a4 = p->unk8;
    p->unk8[0] = 0;
}
