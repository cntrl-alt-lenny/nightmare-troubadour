#include "../game/ov020_effect.h"

extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_FindInGrave(int player, int idx);

int Ov020_CanActivateReviveUnmarkedSelf(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_SlotHasEffectKind(effect->player, 0xb, effect->id, 5) != 0) {
        return 0;
    }
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    return Ov020_FindInGrave(effect->player, effect->copy) >= 0;
}
