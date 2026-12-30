#include "../game/ov020_effect_steps.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_resolve.h"
#include "../game/ov020_summon.h"

int Ov020_ResolveChangeFittingTargetPosition(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int location = Ov020_GetTargetSlot(effect, 0);
        int player = location & 0xff;
        int slot = ((int)(u16)location >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            if (effect->id == 0x1485) {
                Ov020_QueueSetSlotFlag(player, slot, 0x14, 1);
            }
            Ov020_TryChangePosition(effect, player, slot, 0, 0);
        }
    }
    return 0;
}
