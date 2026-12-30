#include "game/ov020_areas.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_target_slot.h"

int Ov020_FitsSlotExchangeControl(Ov020Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    return Ov020_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
