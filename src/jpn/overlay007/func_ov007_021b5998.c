#include "../game/ov007_shared.h"

extern int func_ov007_021b5024(Ov007_021b8ecc *self);

int func_ov007_021b5998(Ov007_021b8ecc *self) {
    switch (self->state) {
    case 0:
        if (self->timer == 3) {
            func_ov007_021b5680(self);
            self->state = 1;
            self->timer = 0;
        }
        break;
    case 1:
        func_ov007_021b5380(self);
        if (self->unk8 != 0) {
            self->unk8 = 0;
            self->state = 2;
            self->timer = 0;
        }
        break;
    case 2:
        func_ov007_021b5024(self);
        if (self->unk8 != 0) {
            self->unk8 = 0;
            self->state = 1;
            self->timer = 0;
        }
        break;
    case 3:
        return 0;
    }
    self->timer++;
    return 1;
}
