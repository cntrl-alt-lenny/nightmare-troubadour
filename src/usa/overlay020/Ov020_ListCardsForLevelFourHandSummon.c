#include "../game/ov020_duel.h"

extern int func_ov020_021c3fbc(int player, int copy);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a99c(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForLevelFourHandSummon(int player, int unusedEffectId, int index) {
    Ov020CardWord *card = &gOv020_Duel.players[player & 1].hand[index];
    int id = card->id;

    if (func_ov020_021c3fbc(player, card->index * 2 + card->player) != 4) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        return;
    }
    if (func_0202a99c(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 11, index);
}
