#include "../game/ov020_duel.h"

extern int func_ov020_022429d0(int player, int target);

int func_ov020_0224b5e4(int player) {
    int own = func_ov020_022429d0(player, player);
    int other = func_ov020_022429d0(player, 1 - player);

    return other - own >= gOv020_Duel.players[player & 1].lifePoints;
}
