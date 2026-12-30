#include "../game/ov020_effect.h"
#include "../game/ov020_field_counts.h"

int Ov020_CanActivateWithFreeMonsterZone(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountFreeMonsterZonesFor(effect, effect->player) != 0;
}
