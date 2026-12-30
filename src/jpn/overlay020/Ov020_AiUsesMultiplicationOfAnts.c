#include "game/card_ids.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesMultiplicationOfAnts(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CountSlotMatches(effect->player, PETIT_MOTH) != 0) {
        return 0;
    }
    return Ov020_AiFindPreferredTribute(effect->player, 0) >= 0;
}
