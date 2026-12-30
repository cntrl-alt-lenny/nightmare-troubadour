#include "../game/ov000_object.h"

extern void func_ov000_021b82a8(Ov000Object *self, int x, int y);

void func_ov000_021b95a8(Ov000Object *self, int x, int y) {
    func_ov000_021b82a8(self, x, y);
    self->unkD1 = 0;
}
