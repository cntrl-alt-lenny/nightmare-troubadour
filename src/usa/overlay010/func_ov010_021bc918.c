#include "../game/ov010_shared.h"

int func_ov010_021bc918(Ov010_021bea8c *self, int value) {
    self->isSecondView = value;
    self->viewChanged = 1;
    return 1;
}
