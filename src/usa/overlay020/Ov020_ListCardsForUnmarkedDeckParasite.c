#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForUnmarkedDeckParasite(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            if (gOv020_Duel.players[player & 1].deck[i].id == 0x12a1 &&
                !Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                                          gOv020_Duel.players[player & 1].deck[i].player +
                                              gOv020_Duel.players[player & 1].deck[i].index * 2)) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
