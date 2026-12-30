#include "../game/ov020_chain_state.h"

extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_021f9b9c(int player, int area, int filter) {
    Ov020Effect *effect = gOv020_Chain.effect;

    if (player == (effect->player ^ effect->swapPlayer) && area == 11) {
        if (Ov020_CountListableCards(player, effect->id, filter) != 0) {
            return 0x800;
        }
    }
    return 0;
}
