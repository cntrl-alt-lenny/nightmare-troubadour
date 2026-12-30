#include "game/ov020_command_ids.h"
#include "game/types.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_slot_effects.h"

/* Clears the key and the value of the first matching effect. The node stays in the chain. */
void Ov020_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value) {
    int node = Ov020_FindSlotEffectIndexByValue(player, slot, effectId, value);

    if (node == 0) {
        return;
    }
    Ov020_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_EFFECT_NODE),
            (u16)((u8)slot | ((u8)node << 8)), 0, 0);
}
