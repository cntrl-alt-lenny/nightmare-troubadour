#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

/* The slot, from the back row or the field zone, or -1. */
int Ov020_FindFaceUpSpellOrTrap(int player, int cardId) {
    int slot;

    for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (id <= 0) {
            continue;
        }
        if (Ov020_GetSlot(player, slot)->faceUp == 0) {
            continue;
        }
        if (id == cardId) {
            return slot;
        }
    }
    return -1;
}
