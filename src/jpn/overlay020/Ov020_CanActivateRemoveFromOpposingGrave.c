#include "../game/ov020_effect.h"

extern int func_ov020_021c7b34(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c1c68(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateRemoveFromOpposingGrave(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int count;

    if (func_ov020_021c7b34(effect->player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(effect->player, 11, 0x14a0) != 0) {
        count = func_ov020_021c1c68(effect->player);
    } else {
        count = Ov020_CountListableCards(effect->player, effect->id, 0);
    }
    return count > 0;
}
