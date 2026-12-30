#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_piles.h"

int Ov020_RemoveRemovedCardByWord(int player, Ov020CardWord *card)
{
    u32 i = 0;

    if (i < gOv020_RemovedCounts[player & 1].value) {
        Ov020CardWord *c;
        c = gOv020_Duel.players[player & 1].removed;
        do {
            if (Ov020_CardWordsEqual(c, card))
                return Ov020_DeleteRemovedCardAt(player, i);
            i++;
            c++;
        } while (i < gOv020_Duel.players[player & 1].removedCount);
    }
    return 0;
}
