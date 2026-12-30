#include "../game/ov020_field_counts.h"
#include "../game/ov020_slot_stats.h"

int Ov020_FindFreeMonsterZone(int player) {
    if (Ov020_CountFreeMonsterZones(player) == 0) {
        return -1;
    }
    return Ov020_FindFreeMonsterZoneUncapped(player);
}
