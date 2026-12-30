#include "../game/ov020_effect.h"

int Ov020_CanActivateRiryoku(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int count = Ov020_CountFittingSlots(effect);

    if (count < 2) {
        return 0;
    }
    return 2;
}
