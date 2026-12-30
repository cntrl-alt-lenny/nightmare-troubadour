#include "game/ov003_shared.h"

extern int func_ov003_021b6be8(Ov003_021b6be8 *self);
extern int func_ov003_021b6720(Ov003_021b6be8 *self);

int func_ov003_021b6e88(Ov003_021b6be8 *self) {
    switch (self->unk4) {
    case 0:
        if (self->unk8 == 3) {
            func_ov003_021b6be8(self);
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 1:
        if (func_ov003_021b6720(self)) {
            self->unk4 = 2;
            self->unk8 = 0;
        }
        break;
    case 2:
        if (self->unk8 > 10) {
            self->unk4 = 1;
            self->unk8 = 0;
        }
        break;
    case 3:
        return 0;
    }
    self->unk8++;
    return 1;
}
