#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern u32 Card_GetType(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForFlaggedGraveSpells(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        do {
            if (Card_GetType(gOv020_Duel.players[player & 1].grave[i].id) == 0x16 &&
                gOv020_Duel.players[player & 1].grave[i].opposingEffect &&
                !gOv020_Duel.players[player & 1].grave[i].fromEarlierTurn) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
