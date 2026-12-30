#include "../game/ov020_activation.h"
#include "../game/ov020_field_counts.h"

int Ov020_CanActivateWithTributableMonster(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountTributableMonstersExcept(effect->player, ~0) > 0;
}
