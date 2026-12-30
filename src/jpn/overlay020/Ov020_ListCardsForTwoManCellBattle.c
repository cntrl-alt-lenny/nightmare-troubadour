#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int func_ov020_021c3e78(int player, int copy);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a95c(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForTwoManCellBattle(int player, int unused, int handIndex) {
    int id = gOv020_Duel.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetFrame(id) != 0) {
        return;
    }
    if (func_ov020_021c3e78(player, gOv020_Duel.players[player & 1].hand[handIndex].player +
                gOv020_Duel.players[player & 1].hand[handIndex].index * 2) != 4) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        return;
    }
    if (func_0202a95c(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 11, handIndex);
}
