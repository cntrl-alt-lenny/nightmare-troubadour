#include "../game/ov020_player.h"
#include "../game/ov020_slot_stats.h"

int Ov020_IsCardActiveAt(int player, int slot, int id) {
    if (id == Ov020_GetSlot(player, slot)->card.id &&
        Ov020_GetSlot(player, slot)->faceUp != 0 &&
        !((Ov020_GetSlot(player, slot)->flags >> 5) & 1) &&
        !((Ov020_GetSlot(player, slot)->flags >> 1) & 1)) {
        return 1;
    }
    return 0;
}
