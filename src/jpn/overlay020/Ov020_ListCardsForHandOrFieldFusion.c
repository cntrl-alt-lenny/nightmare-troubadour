#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int func_ov020_022164d0(int player, int fusionId);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForHandOrFieldFusion(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_ExtraCounts[player & 1].value > i) {
        do {
            if (func_ov020_022164d0(player, (u16)gOv020_Duel.players[player & 1].extra[i].id)) {
                Ov020_AddToCardList(player, 12, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].extraCount);
    }
}
