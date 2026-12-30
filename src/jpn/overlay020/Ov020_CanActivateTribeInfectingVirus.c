#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateTribeInfectingVirus(Ov020Effect *effect, Ov020Effect *previous) {
    return Ov020_CanActivateWithDiscardCost(effect, previous) ? 2 : 0;
}
