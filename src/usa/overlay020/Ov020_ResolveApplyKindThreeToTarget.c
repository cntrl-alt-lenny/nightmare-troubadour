#include "../game/ov020_effect_steps.h"
#include "../game/ov020_resolve.h"

int Ov020_ResolveApplyKindThreeToTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;
    int player, slot;

    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((unsigned short)target >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 3, 0);
        }
    }
    return 0;
}
