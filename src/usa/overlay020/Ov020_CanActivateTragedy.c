#include "../game/ov020_effect.h"

int Ov020_CanActivateTragedy(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 11) {
        if (effect->eventPlayer != 1 - effect->player) {
            return 0;
        }
        if (effect->valueBit14 == 0) {
            return 0;
        }
        return effect->valueBit13 != 0;
    }
    return 0;
}
