#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"

/* i and location have to be declared before mask to match. */
int Ov020_ResolveDestroyUpToTwoTargets(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int location;
    int mask = 0;

    for (i = 0; i < 2; i++) {
        if (Ov020_IsTargetStillThere(effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                mask |= 1 << (slot + (player << 4));
            }
        }
    }
    Ov020_DestroySlots(effect, mask);
    return 0;
}
