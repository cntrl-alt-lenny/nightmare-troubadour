#include "game/ov020_effect_steps.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateShiftingShadows(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (Ov020_CountFittingSlots(effect) >= 2) {
        return 2;
    }
    return 0;
}
