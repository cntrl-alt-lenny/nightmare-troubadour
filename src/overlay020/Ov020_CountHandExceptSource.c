#include "game/ov020_field.h"
#include "game/ov020_chain.h"
#include "game/ov020_card_search.h"
#include "game/ov020_list_actions.h"

/* The number of cards in the hand of the effect's player, less one if this card is in player's
 * hand. */
int Ov020_CountHandExceptSource(Ov020Effect *effect, int player) {
    int index = Ov020_FindInHand(player, effect->copy);
    int handCount = DUEL.players[effect->player & 1].handCount;
    return handCount - (index >= 0);
}
