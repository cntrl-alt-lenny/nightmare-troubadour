#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int func_0202a99c(int card);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForSerpentinePrincess(int player, int unusedCard, int unusedFilter) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].value > i) {
        do {
            Ov020CardWord *card = &gOv020_Duel.players[player & 1].deck[i];
            int id = card->id;

            if (Card_IsMonster(id) != 0 && (int)Card_GetLevel(id) <= 3 &&
                    func_0202a99c(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 &&
                    Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                            card->player + card->index * 2) == 0) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].deckCount);
    }
}
