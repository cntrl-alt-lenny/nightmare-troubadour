#include "game/ov020_list_actions.h"
#include "game/ov020_field.h"
#include "game/ov020_effect.h"
#include "game/ov020_effect_steps.h"

/* The player's deck must hold as many cards as the hand without this card. With no other card in
 * hand, the opponent must have one. */
int Ov020_CanActivateCardDestruction(Ov020Effect *effect) {
    int otherCards = Ov020_CountHandExceptSource(effect, effect->player);

    if (DUEL.players[effect->player & 1].deckCount < (u32)otherCards) {
        return 0;
    }
    if (otherCards == 0 && DUEL.players[(1 - effect->player) & 1].handCount == 0) {
        return 0;
    }
    return 1;
}
