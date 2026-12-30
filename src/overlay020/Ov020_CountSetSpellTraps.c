#include "game/ov020_areas.h"
#include "game/ov020_battle.h"
#include "game/ov020_field_counts.h"

/* Face-down cards in the player's five Spell and Trap zones. */
int Ov020_CountSetSpellTraps(int player) {
    int slot;
    int count;

    count = 0;
    for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
        if (Ov020_GetSlot(player, slot)->card.id != 0 &&
                Ov020_GetSlot(player, slot)->faceUp == 0) {
            count++;
        }
    }
    return count;
}
