#include "../game/ov020_queue.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_duel.h"

void Ov020_QueueSetDuelFlag(int bit, int val)
{
    if (val == (((unsigned)gOv020_Duel.flags >> bit) & 1))
        return;
    Ov020_SetDuelFlag(bit, val);
    Ov020_QueueCommand(DUEL_CMD_SET_DUEL_FLAG, (unsigned short)bit, (unsigned short)val, 0);
}
