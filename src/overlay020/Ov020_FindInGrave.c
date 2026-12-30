#include "game/ov020_field.h"
#include "game/ov020_card_search.h"

/* The position of a copy in the player's grave, or -1. */
int Ov020_FindInGrave(int player, int copy) {
    int side = player & 1;
    u32 graveIndex;
    Ov020CardWord *card;

    graveIndex = 0;
    if (graveIndex < DUEL.players[side].graveCount) {
        card = DUEL.players[side].grave;
        do {
            if (copy == COPY_AT(card)) {
                return graveIndex;
            }
            graveIndex++;
            card++;
        } while (graveIndex < DUEL.players[side].graveCount);
    }
    return -1;
}
