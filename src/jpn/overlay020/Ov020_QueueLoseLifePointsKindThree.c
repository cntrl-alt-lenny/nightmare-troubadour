#include "game/ov020_command_ids.h"
#include "../game/ov020_queue.h"

typedef unsigned short u16;

/* Queue life point loss of kind 3, capped at 65535. */
void Ov020_QueueLoseLifePointsKindThree(int player, int amount) {
    int playerBit;
    if (amount == 0)
        return;
    if (amount > 0xFFFF)
        amount = 0xFFFF;
    playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov020_QueueCommand((u16)(playerBit | DUEL_CMD_LOSE_LIFE_POINTS), (u16)amount, 3, 0);
}
