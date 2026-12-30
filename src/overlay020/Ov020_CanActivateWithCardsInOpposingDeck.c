#include "game/ov020_effect.h"
#include "game/ov020_player_fields.h"

int Ov020_CanActivateWithCardsInOpposingDeck(Ov020Effect *effect) {
    return gOv020_Duel_DeckCount[(1 - effect->player) & 1].value != 0;
}
