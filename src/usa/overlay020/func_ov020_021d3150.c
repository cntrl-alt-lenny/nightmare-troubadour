#include "../game/ov020_display_commands.h"
#include "../game/ov020_card_word.h"

extern void func_ov020_021d31e8(int player, int handIndex, Ov020CardWord *card, int opposing);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

void func_ov020_021d3150(int player, int handIndex) {
    Ov020CardWord *card;

    if (handIndex < 0) {
        return;
    }
    card = Ov020_GetCardWord(player, 0xb, handIndex);
    func_ov020_021d31e8(player, handIndex, (Ov020CardWord *)card, 0);
    if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379, card->player + (card->index << 1)) != 0) {
        Ov020_QueueShowCardEffect(player, 0x1379);
        Ov020_QueueLoseLifePointsByEffect(player, 2000, 0, 0x1379);
    }
}
