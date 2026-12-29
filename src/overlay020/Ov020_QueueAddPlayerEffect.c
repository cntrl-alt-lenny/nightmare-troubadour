#include "game/ov020_areas.h"
#include "game/ov020_slot_effects.h"

/* The u16 parameters in the definition add narrowing instructions here. */
extern void Ov020_QueueAddSlotEffect(int player, int slot, int effectKey, int kindAndParameter,
        int value);

void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value) {
    Ov020_QueueAddSlotEffect(player, PLAYER_EFFECTS, effectKey, kindAndParameter, value);
}
