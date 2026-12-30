/* Ov020_MoveRemovedCopyToEnd: move one of a player's removed cards to the end of the list. */
#include "game/ov020_duel.h"
#include "game/ov020_piles.h"

void Ov020_MoveRemovedCopyToEnd(int player, u16 copy)
{
    int i;
    for (i = gOv020_Duel.players[player & 1].removedCount - 1; i >= 0; i--) {
        Ov020CardWord *card = &gOv020_Duel.players[player & 1].removed[i];
        if (copy == card->index * 2 + card->player) {
            Ov020_CopyCardWord(&gOv020_Duel.players[player & 1].removed[gOv020_Duel.players[player & 1].removedCount], &gOv020_Duel.players[player & 1].removed[i]);
            gOv020_Duel.players[player & 1].removedValues[gOv020_Duel.players[player & 1].removedCount] = gOv020_Duel.players[player & 1].removedValues[i];
            while (i < gOv020_Duel.players[player & 1].removedCount) {
                Ov020_CopyCardWord(&gOv020_Duel.players[player & 1].removed[i], &gOv020_Duel.players[player & 1].removed[i + 1]);
                gOv020_Duel.players[player & 1].removedValues[i] = gOv020_Duel.players[player & 1].removedValues[i + 1];
                i++;
            }
            return;
        }
    }
}
