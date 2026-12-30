#include "game/ov020_field.h"
#include "game/ov020_areas.h"
#include "game/ov020_chain.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_slot_stats.h"

/* Another Spell or Trap of the player that can go to the grave. In a monster slot it must be a Trap
 * Monster. */
int Ov020_FitsSlotEmergencyProvisions(Ov020Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov020_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (COPY(Ov020_GetSlot(player, slot)->card) == effect->copy) {
        return 0;
    }
    return Ov020_CanSlotGoToGrave(player, slot) != 0;
}
