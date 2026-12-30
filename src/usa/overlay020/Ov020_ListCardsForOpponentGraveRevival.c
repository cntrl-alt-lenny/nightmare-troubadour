#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForOpponentGraveRevival(int player, int unusedCard, int unusedFilter) {
    u32 i;
    Ov020CardWord *card;
    int opponent = 1 - player;

    i = 0;
    if (gOv020_Duel_GraveCount[opponent & 1].value > i) {
        card = gOv020_Duel.players[opponent & 1].grave;
        do {
            if (Card_IsMonster(card->id) != 0 && Ov020_CanSpecialSummonFromGrave(player, opponent, i) != 0) {
                Ov020_AddToCardList(opponent, 14, i);
            }
            i++;
            card++;
        } while (i < gOv020_Duel.players[opponent & 1].graveCount);
    }
}
