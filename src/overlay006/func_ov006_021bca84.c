#include "game/ov006_shared.h"

int func_ov006_021bca84(Ov006_021bb7dc *self, int arg) {
    self->unk74 = 0;
    func_ov006_021bc9d8(self, self->unk50 == 0 ? self->unk54 : self->unk58, arg, 0);
    return self->unk74;
}
