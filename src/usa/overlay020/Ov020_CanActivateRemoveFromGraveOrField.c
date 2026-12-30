#include "../game/ov020_effect.h"

extern int func_ov020_021c7c78(int player);
extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateRemoveFromGraveOrField(Ov020Effect *effect, Ov020Effect *previous) {
    if (func_ov020_021c7c78(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(effect->player, 0xb, 0x14a0) != 0) {
        return Ov020_CountMonsters(effect->player) > 1;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) > 0;
}
