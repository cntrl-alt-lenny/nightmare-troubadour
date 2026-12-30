#include "../game/ov020_player_fields.h"
#include "game/card_ids.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern int Card_HasSameName(int first, int second);
void Ov020_ListCardsForGravePolymerization(int player, int unused1, int unused2)
{
    u32 side = player & 1;
    u32 i = 0;
    if (gOv020_Duel_GraveCount[side].value > i) {
        Ov020CardWord *row;
        row = gOv020_Duel.players[side].grave;
        do {
            if (Card_HasSameName(row->id, POLYMERIZATION))
                Ov020_AddToCardList(player, GRAVE, i);
            i++;
            row++;
        } while (i < gOv020_Duel.players[side].graveCount);
    }
}
