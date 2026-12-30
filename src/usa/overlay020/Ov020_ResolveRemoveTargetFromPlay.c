#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_resolve_moves.h"

int Ov020_ResolveRemoveTargetFromPlay(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int out;

    if (Ov020_IsTargetStillThere(effect, 0, &out) != 0) {
        int lo = out & 0xff;
        int hi = ((u16)out >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, lo, hi) != 0) {
            Ov020_RemoveSlotFromPlay(effect, lo, hi, 0);
        }
    }
    return 0;
}
