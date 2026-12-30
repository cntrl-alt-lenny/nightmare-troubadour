#include "../game/ov020_effect_steps.h"
#include "game/ov020_areas.h"
#include "../game/ov020_slot_effects.h"

void Ov020_QueueAddPlayerEffect(int player, u16 effectKey, int kindAndParameter, u16 value) {
    Ov020_QueueAddSlotEffect(player, PLAYER_EFFECTS, effectKey, kindAndParameter, value);
}
