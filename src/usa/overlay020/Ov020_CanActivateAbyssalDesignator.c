#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_chain.h"

/* The opponent has a card in the hand or in the Deck. */
int Ov020_CanActivateAbyssalDesignator(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int opponent = (1 - effect->player) & 1;
    int hasCards = 1;

    if (gOv020_HandCounts[opponent].value == 0 && gOv020_Duel_DeckCount[opponent].value == 0) {
        hasCards = 0;
    }
    return hasCards;
}
