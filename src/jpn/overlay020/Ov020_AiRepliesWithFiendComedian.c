#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_ai.h"

/* Yes when the opponent's Graveyard holds 3 or more cards, and fewer than the computer player's
 * Deck holds. */
int Ov020_AiRepliesWithFiendComedian(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;
    u32 opponentGrave = gOv020_Duel_GraveCount[(1 - player) & 1].value;
    u32 ownDeck = gOv020_Duel_DeckCount[player & 1].value;

    if (opponentGrave >= ownDeck) {
        return 0;
    }
    return (int)opponentGrave >= 3 ? 1 : 0;
}
