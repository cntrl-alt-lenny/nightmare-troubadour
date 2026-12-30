#include "game/ov020_card_word.h"

extern void func_ov020_021d52a4(int player, int handIndex, Ov020CardWord *card, int opposing);

void func_ov020_021d5394(int player, int handIndex, int opposing) {
    func_ov020_021d52a4(player, handIndex, Ov020_GetCardWord(player, 0xb, handIndex), opposing);
}
