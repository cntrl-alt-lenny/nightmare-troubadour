#include "game/ov020_field.h"
#include "game/ov020_chain.h"
#include "game/ov020_list_actions.h"

/* The opponent holds six cards or more, the player at most two besides this one, and the player's
 * Deck has enough cards to draw up to five. */
int Ov020_CanActivateGamble(Ov020Effect *effect) {
    int player = effect->player;
    int handCount;

    if (DUEL.players[(1 - player) & 1].handCount < 6) {
        return 0;
    }
    if (Ov020_CountHandExceptSource(effect, player) > 2) {
        return 0;
    }
    handCount = Ov020_CountHandExceptSource(effect, effect->player);
    return DUEL.players[effect->player & 1].deckCount >= (u32)(5 - handCount);
}
