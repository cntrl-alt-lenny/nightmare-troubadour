#include "game/ov020_effect_steps.h"

int Ov020_CanActivateRiryoku(Ov020Effect *effect, Ov020Effect *previous) {
    int count = Ov020_CountFittingSlots(effect);

    if (count < 2) {
        return 0;
    }
    return 2;
}
