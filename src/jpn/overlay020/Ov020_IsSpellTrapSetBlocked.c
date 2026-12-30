#include "game/ov020_effect_cards.h"
#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_slot_stats.h"

extern int Card_IsPlacedByEffectOnly(int card);

int Ov020_IsSpellTrapSetBlocked(int cardId) {
    if (Ov020_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE) != 0) {
        return 1;
    }
    if (Ov020_IsCardProhibited(cardId, -1) != 0) {
        return 1;
    }
    return Card_IsPlacedByEffectOnly(cardId);
}
