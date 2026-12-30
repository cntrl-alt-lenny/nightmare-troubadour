#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_02281060[];
extern int Ov020_CanActivateSpecialSummonFromList(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateDimensionDistortion(Ov020Effect *effect, Ov020Effect *previous) {
    if (data_ov020_02281060[effect->player & 1].count != 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonFromList(effect, previous);
}
