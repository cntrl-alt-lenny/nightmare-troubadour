#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsFusion(int id);
extern int Ov020_CanSpecialSummonFromGrave(int player, int owner, int idx);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForReFusion(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        do {
            if (Card_IsFusion(gOv020_Duel.players[player & 1].grave[i].id) != 0 &&
                    Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
