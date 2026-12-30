#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForBattleLossesThisTurn(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        do {
            if (Card_IsMonster(gOv020_Duel.players[player & 1].grave[i].id) != 0 &&
                gOv020_Duel.players[player & 1].grave[i].battleDestructionMark &&
                !gOv020_Duel.players[player & 1].grave[i].fromEarlierTurn) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
