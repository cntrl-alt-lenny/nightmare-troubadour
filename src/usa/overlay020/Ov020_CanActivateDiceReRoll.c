#include "../game/ov020_effect.h"
#include "game/ov020_areas.h"
#include "../game/ov020_slot_effects.h"

int Ov020_CanActivateDiceReRoll(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_SlotHasEffectKind(self->player, PLAYER_EFFECTS, self->id, 2) == 0;
}
