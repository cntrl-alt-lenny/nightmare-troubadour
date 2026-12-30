#include "game/ov020_shared.h"

extern Ov020_021bd4e8 *Ov020_GetCardWord(int player, int loc, int idx);
extern void func_ov020_021d52a4(int player, int handIndex, Ov020_021bd4e8 *card, int opposing);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);

void func_ov020_021d520c(int player, int handIndex) {
    Ov020_021bd4e8 *card;

    if (handIndex < 0) {
        return;
    }
    card = Ov020_GetCardWord(player, 0xb, handIndex);
    func_ov020_021d52a4(player, handIndex, card, 0);
    if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379, card->player + (card->index << 1)) != 0) {
        Ov020_QueueShowCardEffect(player, 0x1379);
        func_ov020_021dd8cc(player, 2000, 0, 0x1379);
    }
}
