#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_resolve.h"

/* Super Rejuvenation keeps its own copy as the value of the effect, the other cards keep 0. */
int Ov020_ResolveApplyPlayerEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 value = 0;

    if (effect->id == SUPER_REJUVENATION) {
        value = effect->copy;
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, (u16)value);
    return 0;
}
