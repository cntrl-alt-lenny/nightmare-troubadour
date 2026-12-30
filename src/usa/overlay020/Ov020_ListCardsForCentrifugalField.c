#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int func_ov020_02216d44(int fusionId, int card);
extern int Ov020_CanSpecialSummonFromGrave(int player, int fromPlayer, int idx);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForCentrifugalField(int player, int unusedCard, int fusionId) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        do {
            if (func_ov020_02216d44(fusionId, gOv020_Duel.players[player & 1].grave[i].id) != 0 &&
                Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
