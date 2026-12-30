#include "game/ov020_duel.h"
#include "game/ov020_turn.h"
#include "game/ov020_request.h"

/* Sends request 8 to `player`, unless the other player's deck is empty. */
void Ov020_RequestShowOtherDeck(int player) {
    if (gOv020_Duel.players[(1 - player) & 1].deckCount == 0) {
        return;
    }
    Ov020_StartPlayerRequest(player, 7, 0, 0);
}
