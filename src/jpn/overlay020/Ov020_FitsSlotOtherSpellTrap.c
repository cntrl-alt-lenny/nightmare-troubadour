#include "game/ov020_areas.h"
#include "../game/ov020_player.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_target_slot.h"

int Ov020_FitsSlotOtherSpellTrap(Ov020Effect *effect, int player, int slot) {
    if (slot < MONSTER_SLOTS) {
        if (Ov020_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    return effect->copy != Ov020_GetSlot(player, slot)->card.player + (Ov020_GetSlot(player, slot)->card.index << 1);
}
