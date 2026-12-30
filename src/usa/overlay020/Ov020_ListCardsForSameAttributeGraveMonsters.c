#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetAttribute(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForSameAttributeGraveMonsters(int player, int card, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        do {
            int id = gOv020_Duel.players[player & 1].grave[i].id;

            if (Card_IsMonster(id) && Card_GetAttribute(id) == Card_GetAttribute(card)) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
