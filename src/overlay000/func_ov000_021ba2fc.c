typedef struct {
    short unk0, unk2;
    int unk4, unk8, unkC, unk10;
} Unk94;

typedef struct {
    char pad0[0x94];
    Unk94 unk94;
    char padA8[0xc];
    unsigned unkB4_0 : 1;
    unsigned unkB4_1 : 1;
} Object;

void func_ov000_021ba2fc(Object *obj, int a, int b, int c, int d)
{
    Unk94 *p = &obj->unk94;

    p->unk4 = a;
    p->unk8 = b;
    p->unkC = c;
    p->unk10 = d;
    obj->unk94.unk0 = 0x1000;
    p->unk2 = 0x1000;
    obj->unkB4_0 = 1;
}
