#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

int func_ov020_02242754(int player, int (*accepts)(int player, int slot, int index)) {
    int i;
    int count = 0;
    int other = 1 - player;
    int skip;

    i = 0;
    if (i < gOv020_HandCounts[other & 1].value) {
        do {
            if (accepts(other, 11, i)) {
                count++;
            }
            i++;
        } while (i < gOv020_Duel.players[other & 1].handCount);
    }
    skip = Ov020_Random(count);
    i = 0;
    if (i < gOv020_HandCounts[other & 1].value) {
        do {
            if (accepts(other, 11, i)) {
                if (skip-- == 0) {
                    return i;
                }
            }
            i++;
        } while (i < gOv020_Duel.players[other & 1].handCount);
    }
    return -1;
}
