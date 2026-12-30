#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"
#include "game/ov020_slot_stats.h"

extern Ov020CardWord data_ov020_0227e068[];

int func_ov020_02222094(int player, int index) {
    u32 i = 0;

    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            int id = gOv020_Duel.players[player & 1].hand[i].id;
            int otherId = data_ov020_0227e068[index].id;

            if (otherId == id && !Ov020_IsCardProhibited(id, -1)) {
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return 0;
}
