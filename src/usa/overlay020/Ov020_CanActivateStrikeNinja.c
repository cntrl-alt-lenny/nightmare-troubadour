#include "../game/ov020_effect.h"

extern int func_ov020_021c7c78(int player);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateStrikeNinja(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (func_ov020_021c7c78(effect->player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffectValue(effect->player, 11, 0x16b8, effect->copy) != 0) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 2;
}
