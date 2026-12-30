#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list_actions.h"

extern int Card_GetFlipKind(int id);
void Ov020_ListCardsForNightAssailant(int side, int unused, int excluded)
{
    unsigned int i = 0;
    Ov020CardWord *p;
    int k;
    if (!(i < gOv020_Duel_GraveCount[side & 1].value)) {
        return;
    }
    k = 14;
    p = gOv020_Duel.players[side & 1].grave;
    do {
        if (Card_GetFlipKind(p->id) == 1) {
            if (excluded != p->index * 2 + p->player) {
                Ov020_AddToCardList(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < gOv020_Duel.players[side & 1].graveCount);
}
