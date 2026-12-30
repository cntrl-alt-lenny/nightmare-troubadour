#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListGraveFusionMaterials(int player) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        do {
            if (gOv020_Duel.players[player & 1].grave[i].moveMarks == 2) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
