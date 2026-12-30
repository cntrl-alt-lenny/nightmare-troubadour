#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern int func_ov020_021c7cc4(int player, int cardId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int func_0202a99c(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForCathedralOfNobles(int player, int unusedCard, int unusedFilter) {
    u32 i;

    i = 0;
    if (gOv020_HandCounts[player & 1].value > i) {
        do {
            int id = gOv020_Duel.players[player & 1].hand[i].id;

            if (Card_IsMonster(id) != 0 && func_ov020_021c7cc4(player, (u16)id) != 0) {
                Ov020_AddToCardList(player, 0xb, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    i = 0;
    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            int id = gOv020_Duel.players[player & 1].deck[i].id;

            if (Card_IsMonster(id) != 0 && func_ov020_021c7cc4(player, (u16)id) != 0 &&
                    Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            gOv020_Duel.players[player & 1].deck[i].index * 2 +
                            gOv020_Duel.players[player & 1].deck[i].player) == 0) {
                Ov020_AddToCardList(player, 0xd, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
    i = 0;
    if (gOv020_ExtraCounts[player & 1].value > i) {
        do {
            if (func_0202a99c(gOv020_Duel.players[player & 1].extra[i].id) != 0) {
                Ov020_AddToCardList(player, 0xc, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].extraCount);
    }
}
