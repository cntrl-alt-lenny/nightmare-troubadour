#include "../game/ov006_shared.h"

extern int func_ov006_021ba6a8(Ov006_021bb7dc *self, Ov006_021bd748 *node, int b, int c);

int func_ov006_021ba754(Ov006_021bb7dc *self, int arg) {
    self->unk74 = 0;
    func_ov006_021ba6a8(self, self->unk50 == 0 ? self->unk54 : self->unk58, arg, 0);
    return self->unk74;
}
