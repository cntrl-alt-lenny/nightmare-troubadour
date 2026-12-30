#include "game/ov020_effect_steps.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateWithOtherHandCard(Ov020Effect *effect) {
    return Ov020_CountHandExceptSource(effect, effect->player) > 0;
}
