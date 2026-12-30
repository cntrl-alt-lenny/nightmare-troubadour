#include "game/ov020_command_ids.h"
#include "../game/ov020_queue.h"

typedef unsigned short u16;

void Ov020_QueueLoseLifePointsAsCost(int player, int amount) {
    int v;
    if (amount == 0) {
        return;
    }
    if (amount > 0xFFFF) {
        amount = 0xFFFF;
    }
    v = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov020_QueueCommand((u16)(v | DUEL_CMD_LOSE_LIFE_POINTS), (u16)amount, 2, 0);
}
