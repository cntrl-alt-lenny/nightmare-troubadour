#include "game/ov020_effect_steps.h"
#include "game/ov020_choose_targets.h"

int Ov020_ChooseFieldTargetForOptionTwo(Ov020Effect *effect, Ov020Effect *previous) {
    switch (effect->targets[2]) {
    case 2:
        return Ov020_ChooseFieldTarget(effect, previous);
    default:
        return 1;
    }
}
