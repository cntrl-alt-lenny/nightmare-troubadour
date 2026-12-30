#include "game/ov020_effect_steps.h"
#include "game/ov020_field_counts.h"

int Ov020_CanActivateWithTwoTributableMonsters(Ov020Effect *effect) {
    return Ov020_CountTributableMonstersExcept(effect->player, ~0) > 1;
}
