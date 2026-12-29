#include "game/ov020_ai.h"
#include "game/ov020_decision_cards.h"
#include "game/ov020_field_counts.h"

int Ov020_AiUsesEarthquake(Ov020Effect *effect) {
    return Ov020_CountSlotMatches(effect->player, TRAGEDY) > 0;
}
