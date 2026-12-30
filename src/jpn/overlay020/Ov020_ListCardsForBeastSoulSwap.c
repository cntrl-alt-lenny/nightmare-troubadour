#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int func_ov020_021c3e78(int player, int card);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202a95c(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForBeastSoulSwap(int player, int unused, int handIndex) {
    int id = gOv020_Duel.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 11) {
        return;
    }
    if (gOv020_Chain.effect->targets[2] !=
            func_ov020_021c3e78(player, gOv020_Duel.players[player & 1].hand[handIndex].player +
                    gOv020_Duel.players[player & 1].hand[handIndex].index * 2)) {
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
