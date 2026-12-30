#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

int Ov020_CanActivateSpatialCollapse(Ov020Effect *self, Ov020Effect *unusedContext) {
    if (Ov020_CountFieldCardsIncludingBattle(1 - self->player) > 5) return 0;
    return Ov020_CountFieldCardsIncludingBattle(self->player) <= 5;
}
