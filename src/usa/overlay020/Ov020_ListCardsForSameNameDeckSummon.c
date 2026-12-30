#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern int Card_HasSameName(int first, int second);
extern int func_ov020_021c7cc4(int player, int cardId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForSameNameDeckSummon(int player, int unusedCard, int filter) {
    u32 i = 0;
    int id;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            id = gOv020_Duel.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) != 0 && Card_HasSameName(id, filter) != 0 &&
                    func_ov020_021c7cc4(player, (u16)id) != 0 &&
                    Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            gOv020_Duel.players[player & 1].deck[i].index * 2 +
                            gOv020_Duel.players[player & 1].deck[i].player) == 0) {
                Ov020_AddToCardList(player, 0xd, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
