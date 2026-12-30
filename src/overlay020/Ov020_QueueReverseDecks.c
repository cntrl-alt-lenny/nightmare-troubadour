#include "game/ov020_queue.h"
#include "game/ov020_queue_moves.h"
#include "game/ov020_command_ids.h"

#include "ov020_core.h"

void Ov020_QueueReverseDecks(int reversed) {
    Ov020_QueueCommand(DUEL_CMD_REVERSE_DECKS, (u16)reversed, 0, 0);
}
