#include "../game/ov000_object.h"

extern void func_ov000_021b8250(Ov000Object *obj, int a, int b, int c, int d);
extern void func_ov000_021b8244(Ov000Object *obj, int x, int y);

void func_ov000_021b9538(Ov000Object *obj, Ov000TextureArea *src) {
    func_ov000_021b8250(obj, src->unk4, src->unk8, src->unkC, src->unk10);
    func_ov000_021b8244(obj, src->unkC, src->unk10);
}
