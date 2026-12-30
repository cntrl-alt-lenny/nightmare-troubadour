#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateCombinationAttack(Ov020Effect *effect, Ov020Effect *context) {
    if (data_ov020_0227fc6c.phase != 3) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonWithFreeZone(effect, context);
}
