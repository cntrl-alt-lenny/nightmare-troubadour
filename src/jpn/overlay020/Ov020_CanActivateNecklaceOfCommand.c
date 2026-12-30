#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_chain.h"

/* A card in the player's Deck or in the opponent's hand. */
int Ov020_CanActivateNecklaceOfCommand(Ov020Effect *effect, Ov020Effect *unusedContext) {
    unsigned int player = effect->player;

    if (gOv020_Duel_DeckCount[player & 1].value == 0) {
        if (gOv020_HandCounts[(1 - player) & 1].value == 0) {
            return 0;
        }
    }
    return 1;
}
