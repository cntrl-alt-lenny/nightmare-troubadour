#include "game/ov006_shared.h"

extern int func_ov006_021bc9d8(Ov006_021bc9d8 *self, Ov006_021bc9d8_2 *node, int b, int c);

int func_ov006_021bca84(Ov006_021bc9d8 *self, int arg) {
    self->unk74 = 0;
    func_ov006_021bc9d8(self, self->unk50 == 0 ? self->unk54 : self->unk58, arg, 0);
    return self->unk74;
}
