typedef struct {
    int *unk0;
    int *unk4;
} Unk02044c78;

void func_02043fd0(Unk02044c78 *p) {
    *p->unk0 = 0x41;
    p->unk0 = p->unk4;
    p->unk4 = p->unk0 + 1;
}
