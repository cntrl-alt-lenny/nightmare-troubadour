typedef unsigned int u32;

typedef struct {
    u32 *unk0;
    u32 *unk4;
} Unk02044d10;

void func_020440a8(Unk02044d10 *p, int x, int y, int z) {
    *p->unk0 = 0x24;
    *p->unk4 = ((x >> 6) & 0x3ff) | (((y >> 6) & 0x3ff) << 10) | (((z >> 6) & 0x3ff) << 20);
    p->unk0 = p->unk4 + 1;
    p->unk4 = p->unk0 + 1;
}
