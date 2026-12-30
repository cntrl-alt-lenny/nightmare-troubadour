#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);
extern int func_ov020_021c3fbc(int player, int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForDoubleAttack(int player, int unused, int handIndex) {
    if (Card_IsMonster(gOv020_Duel.players[player & 1].hand[handIndex].id) == 0) {
        return;
    }
    gOv020_Chain.effect->targets[2] = func_ov020_021c3fbc(player,
            gOv020_Duel.players[player & 1].hand[handIndex].player +
            gOv020_Duel.players[player & 1].hand[handIndex].index * 2);
    if (Ov020_CountFittingSlotsOf(gOv020_Chain.effect, player) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 11, handIndex);
}
