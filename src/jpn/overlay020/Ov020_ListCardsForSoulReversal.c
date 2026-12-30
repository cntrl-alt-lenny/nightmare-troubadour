#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern int Card_GetFlipKind(int id);

void Ov020_ListCardsForSoulReversal(int player, int unused1, int unused2) {
    int i = 0;
    if (i < gOv020_Duel_GraveCount[player & 1].value) {
        do {
            if (Card_GetFlipKind(gOv020_Duel.players[player & 1].grave[i].id) == 1)
                Ov020_AddToCardList(player, GRAVE, i);
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
