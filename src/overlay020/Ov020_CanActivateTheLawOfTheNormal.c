#include "game/ov020_effect.h"

int Ov020_CanActivateTheLawOfTheNormal(Ov020Effect *effect) {
    return Ov020_CountFittingSlotsOf(effect, effect->player) == 5 ? 2 : 0;
}
