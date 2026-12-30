#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForWitchOfTheBlackForest(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;
    Ov020CardWord *card;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        card = gOv020_Duel.players[player & 1].deck;
        do {
            if (Card_IsMonster(card->id) && Card_GetDefenceOrUnknown(card->id) <= 1500 &&
                    !Ov020_SlotHasEffectValue(player, 11, 0x12a1, card->player + (card->index << 1))) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
            card++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
