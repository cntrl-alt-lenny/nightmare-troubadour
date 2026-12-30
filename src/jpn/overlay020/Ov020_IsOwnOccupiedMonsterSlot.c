#include "../game/ov020_duel.h"
#include "../game/ov020_slot_stats.h"

int Ov020_IsOwnOccupiedMonsterSlot(Ov020Effect *self, int player, int idx) {
    if (self->player != player)
        return 0;
    if (idx > 4)
        return 0;
    Ov020Slot *slot = Ov020_GetSlot(player, idx);
    return slot->card.id != 0;
}
