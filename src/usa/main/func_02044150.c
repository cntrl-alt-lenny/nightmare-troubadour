typedef unsigned int u32;

typedef struct {
    u32 *unk0;
    u32 *unk4;
} Unk02044db8;

void func_02044150(Unk02044db8 *p, int x, int y, int z) {
    *p->unk0 = 0x21;
    *p->unk4 = ((x >> 3) & 0x3ff) | (((y >> 3) & 0x3ff) << 10) | (((z >> 3) & 0x3ff) << 20);
    p->unk0 = p->unk4 + 1;
    p->unk4 = p->unk0 + 1;
}
