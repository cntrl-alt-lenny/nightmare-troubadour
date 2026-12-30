#include "../game/ov020_card_search.h"
#include "../game/ov020_piles.h"

/* Discards the drawn card from the other player's hand. */
int Ov020_ResolveDropOff(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int handIndex = Ov020_FindInHand(1 - effect->player, effect->eventCopy);

    if (handIndex >= 0) {
        Ov020_DiscardHandCard(1 - effect->player, handIndex, 1);
    }
    return 0;
}
