#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_HasSameName(int first, int second);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void func_ov020_02224b54(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].deck[i].id, 0xfc9) != 0) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
