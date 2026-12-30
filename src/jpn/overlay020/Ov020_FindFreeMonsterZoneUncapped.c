#include "../game/ov020_tables.h"
#include "../game/ov020_slot_stats.h"

int Ov020_FindFreeMonsterZoneUncapped(int player) {
    int i;
    for (i = 0; i < 5; i++) {
        int slot = gOv020_FreeMonsterZoneOrder[i];
        if (Ov020_IsZoneFreeIncludingBattle(player, slot) != 0) {
            return slot;
        }
    }
    return -1;
}
