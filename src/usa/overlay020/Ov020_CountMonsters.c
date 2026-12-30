#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

/* Occupied monster zones of the player. */
int Ov020_CountMonsters(int player) {
    int i;
    int count = 0;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (Ov020_GetSlot(player, i)->card.id != 0) {
            count++;
        }
    }
    return count;
}
