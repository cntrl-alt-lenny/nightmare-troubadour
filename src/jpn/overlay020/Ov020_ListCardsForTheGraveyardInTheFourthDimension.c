#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int func_0202bbd4(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForTheGraveyardInTheFourthDimension(int player,
    int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value <= i) {
        return;
    }
    do {
        if (func_0202bbd4(gOv020_Duel.players[player & 1].grave[i].id) != 0) {
            Ov020_AddToCardList(player, 14, i);
        }
        i++;
    } while (i < gOv020_Duel.players[player & 1].graveCount);
}
