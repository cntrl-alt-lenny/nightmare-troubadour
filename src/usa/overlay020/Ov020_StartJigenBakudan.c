#include "../game/ov020_effect.h"
#include "../game/ov020_leave_field.h"

/* Ov020_StartJigenBakudan: if (tag6 == 2) helper(bit0, fld5); return 1. */

int Ov020_StartJigenBakudan(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    if (self->event == 2) {
        Ov020_TributeOwnSlot(self->player, self->slot);
    }
    return 1;
}
