#include "game/ov020_ai_cards.h"
#include "../game/ov020_ai.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_prediction.h"

int Ov020_AiUsesMindControl(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CountSlotMatches(effect->player, ALTAR_FOR_TRIBUTE) != 0) {
        return 1;
    }
    if (Ov020_CountMonsters(effect->player) != 0) {
        if (Ov020_CountInHand(effect->player, GIFT_OF_THE_MARTYR) != 0) {
            return 1;
        }
        if (Ov020_AiCompareBoards(effect->player) > 0) {
            return 1;
        }
    }
    return 0;
}
