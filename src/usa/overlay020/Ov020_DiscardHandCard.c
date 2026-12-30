#include "game/ov020_areas.h"
#include "../game/ov020_card_word.h"

extern void func_ov020_021d31e8(int player, int handIndex, Ov020CardWord *card, int opposing);

/* `opposing` is not 0 when the other player's effect causes the discard. */
void Ov020_DiscardHandCard(int player, int handIndex, int opposing) {
    func_ov020_021d31e8(player, handIndex, Ov020_GetCardWord(player, HAND, handIndex), opposing);
}
