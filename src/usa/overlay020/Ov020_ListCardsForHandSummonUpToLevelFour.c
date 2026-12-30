#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);
extern int func_ov020_021c3fbc(int player, int card);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a99c(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForHandSummonUpToLevelFour(int player, int unusedCard, int handIndex) {
    int id = gOv020_Duel.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (func_ov020_021c3fbc(player, gOv020_Duel.players[player & 1].hand[handIndex].index * 2 +
            gOv020_Duel.players[player & 1].hand[handIndex].player) > 4) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        return;
    }
    if (func_0202a99c(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 0xb, handIndex);
}
