#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateDimensionDistortion(Ov020Effect *effect, Ov020Effect *previous) {
    if (gOv020_Duel_GraveCount[effect->player & 1].value != 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonFromList(effect, previous);
}
