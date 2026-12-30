#include "game/ov020_effect_steps.h"
#include "game/ov020_costs.h"

int Ov020_CanActivateLifePointChange(Ov020Effect *effect) {
    int buf[2];

    Ov020_ComputeEffectLifePointChanges(effect, buf);
    return buf[0] != 0 || buf[1] != 0;
}
