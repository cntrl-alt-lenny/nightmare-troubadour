#include "game/ov020_field.h"
#include "game/ov020_piles.h"

/* Takes one card out of the removed cards and closes the gap, also in removedValues.
 * Returns 0 if there is no card at that index. */
int Ov020_DeleteRemovedCardAt(u32 player, u32 index) {
    if (index < DUEL.players[player & 1].removedCount) {
        DUEL.players[player & 1].removedCount--;
        for (; index < DUEL.players[player & 1].removedCount; index++) {
            Ov020_CopyCardWord(&DUEL.players[player & 1].removed[index],
                    &DUEL.players[player & 1].removed[index + 1]);
            DUEL.players[player & 1].removedValues[index] =
                    DUEL.players[player & 1].removedValues[index + 1];
        }
        return 1;
    }
    return 0;
}
