#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_choose_targets.h"
#include "../game/ov020_slot_stats.h"

/* A free monster zone of the other player that is not among the zones chosen so far. */
int Ov020_FitsUnusedOpponentMonsterZone(Ov020Effect *effect, int player, int slot) {
    int i;

    if (player == effect->player) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov020_IsZoneFreeIncludingBattle(player, slot) == 0) {
        return 0;
    }
    for (i = 0; i < effect->choiceCount; i++) {
        if ((u16)((u8)player | ((u8)slot << 8)) == effect->targets[i]) {
            return 0;
        }
    }
    return 1;
}
