#include "../game/ov020_duel.h"

extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_02224bf8(int player, int unused, int idx) {
    if (gOv020_Duel.players[player & 1].hand[idx].id == 0x1121) {
        Ov020_AddToCardList(player, 11, idx);
    }
}
