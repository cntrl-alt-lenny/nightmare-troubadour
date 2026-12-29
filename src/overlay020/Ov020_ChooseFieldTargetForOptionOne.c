#include "game/ov020_effect_steps.h"
#include "game/ov020_choose_targets.h"

int Ov020_ChooseFieldTargetForOptionOne(Ov020Effect *effect, Ov020Effect *previous) {
    switch (effect->targets[2]) {
    case 1:
        return Ov020_ChooseFieldTarget(effect, previous);
    case 2:
        return 1;
    default:
        return 1;
    }
}
