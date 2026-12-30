#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

/* The four monsters can be on either side of the field. */

int Ov020_CanActivateNeedleCeiling(Ov020Effect *self, Ov020Effect *unusedContext) {
    int a = Ov020_CountMonsters(1 - self->player);
    int b = Ov020_CountMonsters(self->player);
    return (a + b) >= 4;
}
