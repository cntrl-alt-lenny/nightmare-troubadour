#include "../game/ov020_duel.h"

extern u32 Card_GetType(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a99c(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_022248b8(int player, int unused, int idx) {
    int id = gOv020_Duel.players[player & 1].hand[idx].id;

    if (Card_GetType(id) != 10) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id)) {
        return;
    }
    if (!func_0202a99c(id)) {
        return;
    }
    Ov020_AddToCardList(player, 11, idx);
}
