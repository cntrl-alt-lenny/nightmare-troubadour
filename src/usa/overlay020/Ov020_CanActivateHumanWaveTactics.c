#include "../game/ov020_effect.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateHumanWaveTactics(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_SlotHasEffect(effect->player, 0xb, effect->id) == 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonWithFreeZone(effect, context);
}
