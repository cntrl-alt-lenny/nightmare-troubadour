#include "game/ov020_effect.h"
#include "game/ov020_player_fields.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateWithHandAndSummonPermission(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, unusedContext) == 0) {
        return 0;
    }
    return gOv020_HandCounts[effect->player & 1].value != 0;
}
