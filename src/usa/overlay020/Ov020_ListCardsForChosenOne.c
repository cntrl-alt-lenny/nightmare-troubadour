#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

void Ov020_ListCardsForChosenOne(int player, int unusedCard, int unusedFilter) {
    int i;
    int opponent = 1 - player;

    for (i = 0; i < 3; i++) {
        Ov020_AddToCardList(opponent, HAND, gOv020_Duel.requestValues[i + 1]);
    }
}
