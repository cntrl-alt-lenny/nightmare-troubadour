#include "game/ov020_command_ids.h"
#include "game/ov020_queue.h"
#include "game/ov020_queue_moves.h"

#include "game/ov020_duel.h"

void Ov020_QueueDeckShuffle(int player) {
    unsigned int seed = gOv020_Duel.randomSeed;
    Ov020_QueueCommand((unsigned short)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DECK_SHUFFLE),
            (unsigned short)seed, (unsigned short)(seed >> 16), 0);
}
