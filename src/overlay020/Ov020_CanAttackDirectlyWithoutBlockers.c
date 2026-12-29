#include "game/ov020_attack.h"

/* Ov020_CanAttackDirectlyWithoutBlockers: true iff func_ov020_021c1150(player, slot) holds and the
 * opposite player's func_ov020_021c10c0 is clear. */
int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot) {
    if (func_ov020_021c1150(player, slot) == 0)
        return 0;
    return func_ov020_021c10c0(1 - player) == 0;
}
