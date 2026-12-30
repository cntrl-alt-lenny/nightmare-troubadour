#include "game/ov020_command_ids.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_queue.h"

void Ov020_QueueSetHandOpen(int player, int open) {
    int desired;
    if (open == 0) {
        desired = func_ov020_021c3b68(player);
    } else {
        desired = open;
    }
    {
        int current = Ov020_IsHandOpen(player);
        if (desired == current) {
            return;
        }
        {
            unsigned short tag =
                    (unsigned short)(((player ? DUEL_CMD_PLAYER_BIT : 0)) | DUEL_CMD_SET_HAND_OPEN);
            Ov020_QueueCommand(tag, (unsigned short)desired, 0, 0);
        }
    }
}
