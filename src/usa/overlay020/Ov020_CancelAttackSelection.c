#include "../game/ov020_turn_view.h"
#include "game/ov020_command_ids.h"
#include "../game/ov020_field.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_queue.h"

/* A cancelled replay still uses up the attack. */
void Ov020_CancelAttackSelection(int player, int slot) {
    data_ov020_0227fc6c.battleStep = CHOOSE_ATTACKER;
    data_ov020_0227fc6c.battleStepState = 0;
    if (BATTLE.replay == 0) {
        return;
    }
    {
        int playerBit = player ? DUEL_CMD_PLAYER_BIT : 0;
        u16 command = (u16)(playerBit | DUEL_CMD_SET_ATTACK_USED);
        u16 attackerSlot = (u16)slot;

        Ov020_QueueCommand(command, attackerSlot, 1, 1);
    }
}
