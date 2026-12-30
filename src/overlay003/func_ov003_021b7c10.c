#include "game/ov003_shared.h"

extern int func_ov003_021b7718(Ov003_021b7460 *self);
extern int func_ov003_021b7460(Ov003_021b7460 *self, int);

int func_ov003_021b7c10(Ov003_021b7460 *self) {
    if (self->unk84 > self->unk88) {
        func_ov003_021b7718(self);
    }
    if (self->unk64 != 0 && self->unk6C != 0) {
        func_ov003_021b7460(self, self->unk90);
    }
    return 1;
}
