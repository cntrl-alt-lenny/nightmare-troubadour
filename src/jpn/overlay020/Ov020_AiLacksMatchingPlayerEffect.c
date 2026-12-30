#include "game/ov020_areas.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_slot_effects.h"

int Ov020_AiLacksMatchingPlayerEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0;
}
