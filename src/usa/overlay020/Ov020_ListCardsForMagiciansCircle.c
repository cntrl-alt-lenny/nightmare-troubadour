#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern u32 Card_GetType(int id);
extern int func_0202a99c(int card);
extern int Card_IsSpecialSummonOnly(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForMagiciansCircle(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            int id = gOv020_Duel.players[player & 1].deck[i].id;

            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 2000 &&
                Card_GetType(id) == 0x12 && func_0202a99c(id) != 0 && Card_IsSpecialSummonOnly(id) == 0) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
