#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForPairedExtraDeckSummon(int player, int id, int unusedFilter) {
    u32 i;
    int other;

    switch (id) {
    case 0x1507:
        other = 0x1508;
        break;
    case 0x1508:
        other = 0x1507;
        break;
    }
    i = 0;
    if (gOv020_ExtraCounts[player & 1].value > i) {
        do {
            if (other == gOv020_Duel.players[player & 1].extra[i].id) {
                Ov020_AddToCardList(player, 12, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].extraCount);
    }
}
