#include "game/ov020_effect_steps.h"

int Ov020_CanActivateNormalOrFlipSummonResponse(Ov020Effect *effect) {
    unsigned short field = effect->event;

    if (field != 6 && field != 7) {
        return 0;
    } else {
        return 1;
    }
}
