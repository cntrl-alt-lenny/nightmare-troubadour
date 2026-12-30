#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void func_ov020_022258c8(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;
    Ov020CardWord *card;
    int opponent = 1 - player;

    if (gOv020_Duel_GraveCount[opponent & 1].value > i) {
        card = gOv020_Duel.players[opponent & 1].grave;
        do {
            if (Card_IsMonster(card->id)) {
                Ov020_AddToCardList(opponent, 14, i);
            }
            i++;
            card++;
        } while (i < gOv020_Duel.players[opponent & 1].graveCount);
    }
}
