#include "../game/ov020_duel.h"

extern int func_ov020_021c3e78(int player, int copy);
extern int func_0202a95c(int card);
extern int Card_IsSpecialSummonOnly(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForTributeDoll(int player, int unused, int index) {
    Ov020CardWord *card = &gOv020_Duel.players[player & 1].hand[index];
    int id = card->id;

    if (func_ov020_021c3e78(player, card->index * 2 + card->player) != 7) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        return;
    }
    if (func_0202a95c(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 11, index);
}
