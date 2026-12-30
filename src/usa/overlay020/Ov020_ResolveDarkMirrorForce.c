#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

int Ov020_ResolveDarkMirrorForce(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    Ov020_RemoveSlotsFromPlay(effect, Ov020_GetFittingSlots(effect), 0);
    return 0;
}
