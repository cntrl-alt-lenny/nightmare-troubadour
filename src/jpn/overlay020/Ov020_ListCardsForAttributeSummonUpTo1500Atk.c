#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern u32 Card_GetAttribute(int id);
extern int func_ov020_021c7b80(int player, int cardId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForAttributeSummonUpTo1500Atk(int player, int card, int unusedFilter) {
    u32 i = 0;
    int id;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            id = gOv020_Duel.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                    Card_GetAttribute(id) == Card_GetAttribute(card) &&
                    func_ov020_021c7b80(player, (u16)id)) {
                if (!Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                        gOv020_Duel.players[player & 1].deck[i].index * 2 +
                        gOv020_Duel.players[player & 1].deck[i].player)) {
                    Ov020_AddToCardList(player, 13, i);
                }
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
