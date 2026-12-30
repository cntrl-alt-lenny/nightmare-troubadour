#include "../game/ov020_field.h"
#include "game/ov020_areas.h"
#include "../game/ov020_list_actions.h"
#include "../game/card_text.h"

void Ov020_ListCardsForLevelConversionLab(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, HAND, handIndex);
}
