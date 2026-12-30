#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

/* The acting player's Deck must hold the cards drawn: 3 for Graceful Charity, 2 for Pot of
 * Greed, 1 otherwise. */
int Ov020_CanActivateWithEnoughCardsToDraw(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int needed;
    int player;
    int deckCount;
    switch (effect->id) {
    case GRACEFUL_CHARITY:
        needed = 3;
        break;
    case POT_OF_GREED:
        needed = 2;
        break;
    default:
        needed = 1;
        break;
    }
    player = (effect->player ^ effect->swapPlayer) & 1;
    deckCount = (int)gOv020_Duel_DeckCount[player].value;
    return (unsigned)deckCount >= (unsigned)needed;
}
