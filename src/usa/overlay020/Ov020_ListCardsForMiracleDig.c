#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForMiracleDig(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_RemovedCounts[player & 1].value > i) {
        do {
            if (Card_IsMonster(gOv020_Duel.players[player & 1].removed[i].id) != 0 &&
                (gOv020_Duel.players[player & 1].removedValues[i] & 0xff) != 0x80) {
                Ov020_AddToCardList(player, 15, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].removedCount);
    }
}
