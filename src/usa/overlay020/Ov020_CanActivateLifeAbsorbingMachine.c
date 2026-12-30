#include "../game/ov020_effect.h"
#include "game/card_ids.h"
#include "game/ov020_areas.h"
#include "../game/ov020_slot_effects.h"

typedef unsigned short u16;

/* Checks for the card's current-turn effect in player effect slot 11. */
int Ov020_CanActivateLifeAbsorbingMachine(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_SlotHasCurrentTurnEffect(self->player, PLAYER_EFFECTS, LIFE_ABSORBING_MACHINE);
}
