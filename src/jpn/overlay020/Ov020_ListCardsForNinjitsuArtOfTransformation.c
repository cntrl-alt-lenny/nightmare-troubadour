#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetLevel(int id);
extern int func_ov020_021c3e78(int player, int copy);
extern int func_0202a95c(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForNinjitsuArtOfTransformation(int player, int unusedEffectId, int maxLevel) {
    u32 i;

    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            int id = gOv020_Duel.players[player & 1].hand[i].id;
            u32 type = Card_GetType(id);

            if (type == 10 || type == 11 || type == 16) {
                if (func_ov020_021c3e78(player,
                            gOv020_Duel.players[player & 1].hand[i].index * 2
                                    + gOv020_Duel.players[player & 1].hand[i].player) <= (u32)maxLevel
                    && func_0202a95c(id) != 0 && Card_IsSpecialSummonOnly(id) == 0
                    && Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            gOv020_Duel.players[player & 1].hand[i].index * 2
                                    + gOv020_Duel.players[player & 1].hand[i].player) == 0) {
                    Ov020_AddToCardList(player, 0xb, i);
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        do {
            int id = gOv020_Duel.players[player & 1].deck[i].id;
            u32 type = Card_GetType(id);

            if (type == 10 || type == 11 || type == 16) {
                if (Card_GetLevel(id) <= (u32)maxLevel
                    && func_0202a95c(id) != 0 && Card_IsSpecialSummonOnly(id) == 0
                    && Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                            gOv020_Duel.players[player & 1].deck[i].index * 2
                                    + gOv020_Duel.players[player & 1].deck[i].player) == 0) {
                    Ov020_AddToCardList(player, 0xd, i);
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
