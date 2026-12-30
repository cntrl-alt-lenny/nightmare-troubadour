#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_counters.h"

/* Each occupied face-up slot contributes its spell counter count. */
int Ov020_CountSpellCountersOf(int player) {
    int slot;
    int total = 0;

    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0 && Ov020_GetSlot(player, slot)->faceUp != 0) {
            total += Ov020_GetSlotSpellCounterCount(player, slot);
        }
    }
    return total;
}
