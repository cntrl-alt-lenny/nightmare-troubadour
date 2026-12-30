#include "../game/ov020_chain.h"
#include "../game/ov020_leave_field.h"

int Ov020_ResolveBottomlessTrapHole(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int mask = Ov020_GetFittingSlots(effect);
    Ov020_RemoveSlotsFromPlay(effect, mask, 2);
    return 0;
}
