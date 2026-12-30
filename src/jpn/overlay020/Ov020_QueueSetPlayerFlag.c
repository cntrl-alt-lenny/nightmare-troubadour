#include "game/ov020_areas.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_queue.h"

#include "../game/ov020_duel.h"

void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled) {
    if (enabled != ((Ov020_GetSlot(player, PLAYER_EFFECTS)->flags >> bit) &
            1)) {
        Ov020_SetPlayerFlag(player, bit, enabled);
        Ov020_QueueCommand((unsigned short)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                                            DUEL_CMD_SET_PLAYER_FLAG),
                bit, enabled, 0);
    }
}
