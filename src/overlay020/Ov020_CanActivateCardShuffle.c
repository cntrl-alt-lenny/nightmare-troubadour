#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_activation.h"

/* Once per turn, when either player has a card in the deck. */
int Ov020_CanActivateCardShuffle(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount != 0) {
        return 1;
    }
    return DUEL.players[(1 - effect->player) & 1].deckCount != 0;
}
