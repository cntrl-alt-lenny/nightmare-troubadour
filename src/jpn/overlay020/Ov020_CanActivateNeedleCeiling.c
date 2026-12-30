#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

/* The four monsters can be on either side of the field. */

int Ov020_CanActivateNeedleCeiling(Ov020Effect *self, Ov020Effect *unusedContext) {
    int a = func_ov020_021c1c68(1 - self->player);
    int b = func_ov020_021c1c68(self->player);
    return (a + b) >= 4;
}
