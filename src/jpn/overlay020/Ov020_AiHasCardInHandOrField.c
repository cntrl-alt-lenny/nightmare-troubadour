#include "../game/ov020_field.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiHasCardInHandOrField(int player, int cardId) {
    if (Ov020_CountInHand(player, (u16)cardId) != 0) {
        return 1;
    }
    return Ov020_CountSlotMatches(player, cardId) != 0;
}
