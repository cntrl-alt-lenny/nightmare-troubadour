#include "../game/ov003_shared.h"

extern int func_ov003_021b5678(Ov003_021bb224 *self);

int func_ov003_021b5b70(Ov003_021bb224 *self) {
    if (self->unk84 > self->unk88) {
        func_ov003_021b5678(self);
    }
    if (self->unk64 != 0 && self->unk6C != 0) {
        func_ov003_021b53c0(self, self->unk90);
    }
    return 1;
}
