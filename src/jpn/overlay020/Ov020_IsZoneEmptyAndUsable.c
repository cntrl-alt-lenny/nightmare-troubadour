#include "../game/ov020_field.h"
#include "../game/ov020_slot_stats.h"

int Ov020_IsZoneEmptyAndUsable(int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id != 0) {
        return 0;
    }
    return Ov020_IsZoneUsable(player, slot) != 0;
}
