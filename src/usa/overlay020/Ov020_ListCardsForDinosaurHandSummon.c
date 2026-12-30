#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int func_0202a99c(int card);
extern int Card_IsSpecialSummonOnly(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForDinosaurHandSummon(int player, int unused, int index) {
    int id = gOv020_Duel.players[player & 1].hand[index].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 9) {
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
