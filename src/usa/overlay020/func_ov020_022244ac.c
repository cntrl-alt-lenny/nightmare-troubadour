#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void func_ov020_022244ac(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[(1 - player) & 1].value > i) {
        do {
            if (Card_IsMonster(gOv020_Duel.players[(1 - player) & 1].grave[i].id)) {
                Ov020_AddToCardList(1 - player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[(1 - player) & 1].graveCount);
    }
}
