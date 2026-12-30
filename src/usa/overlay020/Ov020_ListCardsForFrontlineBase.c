#include "../game/ov020_duel.h"

extern int Card_IsUnion(int id);
extern int func_ov020_021c3fbc(int player, int copy);
extern int func_0202a99c(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForFrontlineBase(int player, int unused, int index) {
    int id = gOv020_Duel.players[player & 1].hand[index].id;

    if (Card_IsUnion(id) == 0) {
        return;
    }
    if (func_ov020_021c3fbc(player, gOv020_Duel.players[player & 1].hand[index].index * 2 +
                                        gOv020_Duel.players[player & 1].hand[index].player) > 4) {
        return;
    }
    if (func_0202a99c(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 11, index);
}
