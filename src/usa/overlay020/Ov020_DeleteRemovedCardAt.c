#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_piles.h"

/* Takes one card out of the removed cards and closes the gap, also in removedValues.
 * Returns 0 if there is no card at that index. */
int Ov020_DeleteRemovedCardAt(u32 player, u32 index) {
    if (index < gOv020_RemovedCounts[player & 1].value) {
        gOv020_RemovedCounts[player & 1].value--;
        if (index < gOv020_RemovedCounts[player & 1].value) {
            do {
                Ov020_CopyCardWord(&DUEL.players[player & 1].removed[index],
                        &DUEL.players[player & 1].removed[index + 1]);
                DUEL.players[player & 1].removedValues[index] =
                        DUEL.players[player & 1].removedValues[index + 1];
                index++;
            } while (index < DUEL.players[player & 1].removedCount);
        }
        return 1;
    }
    return 0;
}
