#include "../game/ov006_shared.h"

extern void *func_ov006_021bab60(Ov006_021bb7dc *self, void *a, int b);

void *func_ov006_021babd0(Ov006_021bb7dc *self, int arg) {
    return func_ov006_021bab60(self, self->unk50 == 0 ? self->unk54 : self->unk58, arg);
}
