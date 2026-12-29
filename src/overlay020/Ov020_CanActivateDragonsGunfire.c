#include "game/ov020_effect.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateDragonsGunfire(Ov020Effect *effect, Ov020Effect *previous) {
    return Ov020_CanActivateWithFaceUpDragon(effect) ? 2 : 0;
}
