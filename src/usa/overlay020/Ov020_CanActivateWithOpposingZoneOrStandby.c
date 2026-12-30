#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

/* Standby skips the opposing zone check. */

typedef unsigned short u16;

int Ov020_CanActivateWithOpposingZoneOrStandby(Ov020Effect *self, Ov020Effect *unusedContext) {
    if (self->event == 2) return 1;
    return Ov020_CountFreeMonsterZonesFor(self, 1 - self->player) != 0;
}
