#include "game/ov000_object.h"

extern void func_ov000_021ba2fc(Ov000Object *obj, int a, int b, int c, int d);
extern void func_ov000_021ba2f0(Ov000Object *obj, int x, int y);

void func_ov000_021bb5e4(Ov000Object *obj, Ov000TextureArea *src) {
    func_ov000_021ba2fc(obj, src->unk4, src->unk8, src->unkC, src->unk10);
    func_ov000_021ba2f0(obj, src->unkC, src->unk10);
}
