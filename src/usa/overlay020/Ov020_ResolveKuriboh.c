#include "../game/ov020_queue.h"
#include "../game/ov020_effect.h"
#include "game/ov020_command_ids.h"

int Ov020_ResolveKuriboh(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueCommand((u16)((self->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CANCEL_BATTLE_DAMAGE),
            0, 0, 0);
    return 0;
}
