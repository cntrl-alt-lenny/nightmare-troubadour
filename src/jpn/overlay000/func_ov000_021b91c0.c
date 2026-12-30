#include "../game/ov000_object.h"

extern void func_ov000_021b949c(Ov000Object *obj, int *x, int *y);

void func_ov000_021b91c0(Ov000Object *obj, int x, int y) {
    int offsetX;
    int offsetY;

    func_ov000_021b949c(obj, &offsetX, &offsetY);
    obj->unkD1 = 0xff;
    obj->unkC4 = offsetX;
    obj->unkC8 = offsetY;
    obj->unkBC = x + (obj->unk5c >> 1) - offsetX;
    obj->unkC0 = y + (obj->unk60 >> 1) - offsetY;
}
