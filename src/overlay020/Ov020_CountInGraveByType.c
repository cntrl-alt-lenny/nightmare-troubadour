#include "game/ov020_field.h"
#include "game/ov020_card_search.h"

extern u32 Card_GetType(int id);

int Ov020_CountInGraveByType(int player, int type) {
    u32 i;
    u32 count = 0;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (type == Card_GetType(DUEL.players[player & 1].grave[i].id)) {
            count++;
        }
    }
    return count;
}
