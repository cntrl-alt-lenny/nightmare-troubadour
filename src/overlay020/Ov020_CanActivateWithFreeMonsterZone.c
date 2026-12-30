#include "game/ov020_effect_steps.h"
#include "game/ov020_field_counts.h"

int Ov020_CanActivateWithFreeMonsterZone(Ov020Effect *effect) {
    return Ov020_CountFreeMonsterZonesFor(effect, effect->player) != 0;
}
