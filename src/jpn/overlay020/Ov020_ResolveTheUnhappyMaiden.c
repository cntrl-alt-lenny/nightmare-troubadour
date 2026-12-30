#include "../game/ov020_queue.h"
#include "../game/ov020_effect.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_resolve.h"

int Ov020_ResolveTheUnhappyMaiden(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueCommand((u16)((self->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_END_BATTLE_PHASE), 1,
            0, 0);
    return 0;
}
