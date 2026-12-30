#include "game/ov020_queue.h"
#include "game/ov020_command_ids.h"
#include "game/ov020_display_commands.h"

#include "ov020_core.h"

void Ov020_QueueShowHandCard(int player, int copy) {
    Ov020_QueueCommand(
            (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_HAND_CARD), (u16)copy, 0, 0);
}
