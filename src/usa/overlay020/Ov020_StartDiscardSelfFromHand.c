#include "../game/ov020_card_search.h"
#include "../game/ov020_costs.h"

/* The cost is discarding this card from the hand. */
int Ov020_StartDiscardSelfFromHand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int handIndex = Ov020_FindInHand(effect->player, effect->copy);

    if (handIndex >= 0) {
        func_ov020_021d3150(effect->player, handIndex);
    }
    return 1;
}
