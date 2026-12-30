typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;

typedef struct {
    u32 *unk0;
    u32 *unk4;
} Unk02044d64;

void func_020440fc(Unk02044d64 *p, int x, int y) {
    s16 a = x >> 8;
    s16 b = y >> 8;

    *p->unk0 = 0x22;
    *p->unk4 = (u16)a | ((u16)b << 16);
    p->unk0 = p->unk4 + 1;
    p->unk4 = p->unk0 + 1;
}
