#include "../game/ov000_object.h"

extern void func_ov000_021b959c(Ov000Object *obj, int *x, int *y);

void func_ov000_021b932c(Ov000Object *obj, int x, int y) {
    int offsetX;
    int offsetY;

    func_ov000_021b959c(obj, &offsetX, &offsetY);
    obj->unkD1 = 0xff;
    obj->unkC4 = offsetX;
    obj->unkC8 = offsetY;
    obj->unkBC = x - offsetX;
    obj->unkC0 = y - offsetY;
}
