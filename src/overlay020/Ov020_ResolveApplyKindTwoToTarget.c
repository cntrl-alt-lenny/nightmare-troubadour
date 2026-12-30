#include "game/ov020_effect_steps.h"
#include "game/ov020_effects.h"
#include "game/ov020_resolve.h"

int Ov020_ResolveApplyKindTwoToTarget(Ov020Effect *effect) {
    int target;
    unsigned short location;
    int player, slot;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        location = (unsigned short)target;
        player = target & 0xff;
        slot = (location >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_TryAddSlotEffect(effect, player, slot, effect->id, 2, 0);
        }
    }
    return 0;
}
