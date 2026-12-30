#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern u32 Card_GetLevel(int id);

int func_ov020_021c3d50(int player) {
    u32 i = 0;
    int count = 0;

    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            if ((int)Card_GetLevel(gOv020_Duel.players[player & 1].hand[i].id) >= 5) {
                count++;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return count;
}
