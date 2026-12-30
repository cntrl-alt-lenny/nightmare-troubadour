#include "game/ov020_queue.h"
#include "game/ov020_command_ids.h"
#include "game/ov020_display_commands.h"

#include "ov020_core.h"

void Ov020_QueueWait(int threshold) {
    Ov020_QueueCommand(DUEL_CMD_WAIT, (u16)threshold, 0, 0);
}
