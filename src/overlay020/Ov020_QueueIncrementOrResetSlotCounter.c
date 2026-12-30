#include "game/ov020_player.h"
#include "game/ov020_queue.h"
#include "game/ov020_command_ids.h"
#include "game/ov020_counters.h"

#include "ov020_core.h"

extern int func_0202a7f8(int id);

/* A zero counter limit skips both operations. Skip a requested reset only when
 * func_ov020_021bdaa4 returns 0. */
void Ov020_QueueIncrementOrResetSlotCounter(int player, int slot, int increment) {
    int limit = func_0202a7f8(Ov020_GetSlot(player, slot)->card.id);

    if (limit == 0) {
        return;
    }
    if (increment != 0) {
        Ov020_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER),
                (u16)slot, 1, 0);
        return;
    }
    {
        int count = func_ov020_021bdaa4(player, slot);

        if (count == 0) {
            return;
        }
    }
    Ov020_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER),
            (u16)slot, 0, 0);
}
