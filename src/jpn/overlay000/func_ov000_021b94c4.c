#include "../game/ov000_object.h"

extern void func_ov000_021b81d8(Ov000Object *self, int x, int y);

void func_ov000_021b94c4(Ov000Object *self, int x, int y) {
    func_ov000_021b81d8(self, x, y);
    self->unkD1 = 0;
}
