#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForHumanWaveTactics(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            int id = gOv020_Duel.players[player & 1].deck[i].id;

            if (Card_IsMonster(id) != 0 && (int)Card_GetLevel(id) <= 2 && Card_GetFrame(id) == 0) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
