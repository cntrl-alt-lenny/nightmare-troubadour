#include "../game/ov020_effect.h"

int Ov020_CanActivateForcedRequisition(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 29) {
        return effect->eventPlayer == effect->player;
    }
    return 0;
}
