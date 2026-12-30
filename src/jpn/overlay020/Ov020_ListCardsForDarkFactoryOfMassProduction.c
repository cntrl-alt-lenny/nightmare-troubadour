#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/card_data.h"
#include "../game/ov020_list_actions.h"

void Ov020_ListCardsForDarkFactoryOfMassProduction(int side, int unused1, int unused2)
{
    unsigned int i = 0;

    if (i < gOv020_Duel_GraveCount[side & 1].value) {
        do {
            if (Card_GetFrame(gOv020_Duel.players[side & 1].grave[i].id) == 0)
                Ov020_AddToCardList(side, GRAVE, i);
            i++;
        } while (i < gOv020_Duel.players[side & 1].graveCount);
    }
}
