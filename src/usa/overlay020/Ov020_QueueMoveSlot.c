#include "game/ov020_command_ids.h"
#include "../game/ov020_field.h"
#include "../game/ov020_events.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_slot_effects.h"

/* Moves a card to an empty slot. Both places have the player in the low byte and the slot in the
 * high byte. */
void Ov020_QueueMoveSlot(u16 source, u16 destination) {
    int sourcePlayer = source & 0xff;
    int sourceSlot = (source >> 8) & 0xff;
    int targetPlayer = destination & 0xff;
    int targetSlot = (destination >> 8) & 0xff;

    if (Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id == 0) {
        return;
    }
    if (Ov020_GetSlot(targetPlayer, targetSlot)->card.id != 0) {
        return;
    }
    Ov020_UnlinkViserDesOnControlChange(source, destination);
    Ov020_QueueCommand((u16)((sourcePlayer ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_MOVE_SLOT), source,
            destination, 0);
    Ov020_TriggerControlChangeEffects(source, destination);
}
