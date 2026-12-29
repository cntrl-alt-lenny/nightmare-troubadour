#include "game/ov020_effect.h"
#include "game/ov020_counters.h"

/* Count spell counters on both sides. */

int Ov020_CanActivateExhaustingSpell(Ov020Effect *self) {
    int n = Ov020_CountSpellCountersOf(self->player);
    return n + Ov020_CountSpellCountersOf(1 - self->player) > 0;
}
