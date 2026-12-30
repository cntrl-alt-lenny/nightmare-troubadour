#include "game/ov020_shared.h"

extern Ov020_021bd4e8 *Ov020_GetCardWord(int player, int loc, int idx);
extern void func_ov020_021d52a4(int player, int handIndex, Ov020_021bd4e8 *card, int opposing);

void func_ov020_021d5394(int player, int handIndex, int opposing) {
    func_ov020_021d52a4(player, handIndex, Ov020_GetCardWord(player, 0xb, handIndex), opposing);
}
