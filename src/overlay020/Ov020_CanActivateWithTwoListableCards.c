#include "game/ov020_effect_steps.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateWithTwoListableCards(Ov020Effect *effect) {
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 2;
}
