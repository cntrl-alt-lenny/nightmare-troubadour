#include "../game/ov020_duel.h"

extern int Ov020_CardHasAttribute(int id, int attribute);
extern int func_ov020_021c3e78(int player, int copy);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a95c(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForHiddenSoldier(int player, int unusedCard, int handIndex) {
    int id = gOv020_Duel.players[player & 1].hand[handIndex].id;

    if (Ov020_CardHasAttribute(id, 2) == 0) {
        return;
    }
    if (func_ov020_021c3e78(player, gOv020_Duel.players[player & 1].hand[handIndex].index * 2 +
            gOv020_Duel.players[player & 1].hand[handIndex].player) > 4) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        return;
    }
    if (func_0202a95c(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 0xb, handIndex);
}
