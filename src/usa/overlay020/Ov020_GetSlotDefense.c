#include "../game/ov020_core.h"
#include "../game/ov020_slot_stats.h"

int Ov020_GetSlotDefense(int player, int slot) {
    Ov020CardStats stats;
    Ov020_ComputeCardStats(player, slot, &stats);
    return stats.defense;
}
