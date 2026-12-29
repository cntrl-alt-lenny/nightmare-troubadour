#include "game/ov020_effect_steps.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_resolve_moves.h"

int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
    return 0;
}
