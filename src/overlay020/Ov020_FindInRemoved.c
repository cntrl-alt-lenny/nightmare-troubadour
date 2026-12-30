#include "game/ov020_field.h"
#include "game/ov020_card_search.h"

/* Index of a copy among the player's removed cards, or -1. */
s32 Ov020_FindInRemoved(u32 player, u32 copy) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].removedCount; i++) {
        if (copy == COPY(DUEL.players[player & 1].removed[i])) {
            return i;
        }
    }
    return -1;
}
