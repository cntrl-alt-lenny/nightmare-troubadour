#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

int func_ov020_021c3e50(int player, u32 cardId) {
    u32 i = 0;

    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            if (gOv020_Duel.players[player & 1].hand[i].id == cardId) {
                return i;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return -1;
}
