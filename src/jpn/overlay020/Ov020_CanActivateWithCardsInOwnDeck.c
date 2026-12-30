#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

int Ov020_CanActivateWithCardsInOwnDeck(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return gOv020_Duel_DeckCount[(effect->player ^ effect->swapPlayer) & 1].value != 0;
}
