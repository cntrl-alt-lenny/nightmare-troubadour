#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateDragonsGunfire(Ov020Effect *effect, Ov020Effect *context) {
    return Ov020_CanActivateWithFaceUpDragon(effect, context) ? 2 : 0;
}
