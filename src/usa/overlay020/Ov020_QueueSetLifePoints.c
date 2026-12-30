#include "game/ov020_command_ids.h"
#include "../game/ov020_queue.h"

typedef unsigned short u16;

void Ov020_QueueSetLifePoints(int player, int lifePoints) {
    int v;
    if (lifePoints > 0xFFFF) {
        lifePoints = 0xFFFF;
    }
    v = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov020_QueueCommand((u16)(v | DUEL_CMD_SET_LIFE_POINTS), (u16)lifePoints, 0, 0);
}
