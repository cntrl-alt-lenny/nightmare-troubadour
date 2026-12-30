#include "../game/ov020_slot_stats.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_summon_rules.h"
#include "../game/ov020_target_slot.h"

/* A monster that the effect's player can Tribute. With no free zone left, the Tribute must also
 * make room on that player's own side. */
int Ov020_FitsSlotDimensionMagic(Ov020Effect *effect, int player, int slot) {
    if (Ov020_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return 1;
}
