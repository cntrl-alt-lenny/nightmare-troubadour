#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern unsigned int Card_GetIcon(int id);

void Ov020_ListCardsForFairyOfTheSpring(int player, int unused1, int unused2) {
    unsigned int i = 0;

    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            if (Card_GetIcon(gOv020_Duel.players[player & 1].grave[i].id) == 3) {
                Ov020_AddToCardList(player, GRAVE, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
