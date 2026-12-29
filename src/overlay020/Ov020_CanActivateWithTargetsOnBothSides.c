#include "game/ov020_effect_steps.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateWithTargetsOnBothSides(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
        return 0;
    }
    return Ov020_CountFittingSlotsOf(effect, effect->player) != 0 ? 2 : 0;
}
