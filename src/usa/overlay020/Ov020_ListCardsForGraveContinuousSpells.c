#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);

void Ov020_ListCardsForGraveContinuousSpells(int side, int unused1, int unused2)
{
    unsigned int i = 0;

    if (i < gOv020_Duel_GraveCount[side & 1].value) {
        do {
            if (Card_GetType(gOv020_Duel.players[side & 1].grave[i].id) == 0x16 &&
                Card_GetIcon(gOv020_Duel.players[side & 1].grave[i].id) == 4)
                Ov020_AddToCardList(side, GRAVE, i);
            i++;
        } while (i < gOv020_Duel.players[side & 1].graveCount);
    }
}
