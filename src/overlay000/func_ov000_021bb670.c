#include "game/ov000_object.h"

extern void func_ov000_021ba384(Ov000Object *self, int x, int y);

void func_ov000_021bb670(Ov000Object *self, int x, int y) {
    func_ov000_021ba384(self, x, y);
    self->unkD1 = 0;
}
