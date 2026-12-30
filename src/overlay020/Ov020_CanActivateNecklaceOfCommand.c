#include "game/ov020_field.h"
#include "game/ov020_chain.h"

/* A card in the player's Deck or in the opponent's hand. */
int Ov020_CanActivateNecklaceOfCommand(Ov020Effect *effect) {
    unsigned int player = effect->player;

    if (DUEL.players[player & 1].deckCount != 0) {
        goto yes;
    }
    if (DUEL.players[(1 - player) & 1].handCount == 0) {
        return 0;
    }
yes:
    return 1;
}
