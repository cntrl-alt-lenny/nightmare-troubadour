/* Count copies with this exact card ID in the player's Graveyard. */
#include "game/ov020_duel.h"
#include "game/ov020_card_search.h"

int Ov020_CountInGraveByExactId(int side, u32 id)
{
    int result = 0;
    u32 i;
    for (i = 0; i < gOv020_Duel.players[side & 1].graveCount; i++) {
        if (gOv020_Duel.players[side & 1].grave[i].id == id) result++;
    }
    return result;
}
