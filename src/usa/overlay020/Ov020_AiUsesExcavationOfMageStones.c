#include "game/ov020_ai_cards.h"
#include "game/card_ids.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_card_search.h"

int Ov020_AiUsesExcavationOfMageStones(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountInHand(effect->player, SINISTER_SERPENT) || Ov020_CountInHand(effect->player,
            NIGHT_ASSAILANT);
}
