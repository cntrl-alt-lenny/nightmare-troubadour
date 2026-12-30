#include "../game/ov000_object.h"

void func_ov000_021b8250(Ov000Object *obj, int a, int b, int c, int d)
{
    Ov000TextureArea *p = &obj->unk94;

    p->unk4 = a;
    p->unk8 = b;
    p->unkC = c;
    p->unk10 = d;
    obj->unk94.unk0 = 0x1000;
    p->unk2 = 0x1000;
    obj->unkB4_0 = 1;
}
