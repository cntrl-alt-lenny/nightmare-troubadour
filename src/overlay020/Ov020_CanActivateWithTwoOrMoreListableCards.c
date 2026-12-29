#include "game/ov020_effect_steps.h"

int Ov020_CanActivateWithTwoOrMoreListableCards(Ov020Effect *effect) {
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 2;
}
