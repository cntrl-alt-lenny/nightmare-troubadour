#include "../game/ov020_duel.h"

extern int func_ov020_02242c58(int player, int target);

int func_ov020_0224b86c(int player) {
    int own = func_ov020_02242c58(player, player);
    int other = func_ov020_02242c58(player, 1 - player);

    return other - own >= gOv020_Duel.players[player & 1].lifePoints;
}
