#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern u32 Card_GetLevel(int id);
extern int func_0202a99c(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForMetamorphosis(int player, int unusedCard, int filter) {
    u32 level = filter;
    u32 i = 0;

    if (gOv020_ExtraCounts[player & 1].value > i) {
        do {
            int id = gOv020_Duel.players[player & 1].extra[i].id;

            if (level == Card_GetLevel(id) && func_0202a99c(id)) {
                Ov020_AddToCardList(player, 12, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].extraCount);
    }
}
