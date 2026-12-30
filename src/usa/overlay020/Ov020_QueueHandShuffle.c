#include "game/ov020_command_ids.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"

void Ov020_QueueHandShuffle(int player) {
    unsigned int seed = TURN.randomSeed;
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov020_QueueCommand((u16)(playerBit | DUEL_CMD_HAND_SHUFFLE), (u16)seed, (u16)(seed >> 16), 0);
}
