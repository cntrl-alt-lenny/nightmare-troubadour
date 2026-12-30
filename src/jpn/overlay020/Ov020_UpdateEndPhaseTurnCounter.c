#include "game/ov020_command_ids.h"
#include "../game/ov020_field.h"
#include "../game/ov020_duel.h"
#include "game/ov020_areas.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_end_phase.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_slot_effects.h"

int Ov020_UpdateEndPhaseTurnCounter(int player, int effectId, int duration) {
    u32 index;
    if (Ov020_SlotHasEffect(player, PLAYER_EFFECTS, effectId) != 0) {
        index = Ov020_GetSlot(player, PLAYER_EFFECTS)->chain;
        while (index != 0) {
            Ov020Node *entry = &data_ov020_0227fb74[index];
            index = entry->next;
            if (entry->kind == 1 && entry->effectId == effectId) {
                Ov020_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER,
                        effectId, 1, duration - entry->remainingTurnPairs);
            }
        }
    }
    return 1;
}
