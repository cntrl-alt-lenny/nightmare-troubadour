#include "../game/ov020_effect_steps.h"
#include "../game/ov020_events.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_queue.h"

int Ov020_ResolveSoulTaker(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_BeginEventGroup();
            if (Ov020_TryDestroySlot(effect, player, slot) != 0) {
                Ov020_QueueGainLifePoints(1 - effect->player, 1000);
            }
            Ov020_EndEventGroup();
        }
    }
    return 0;
}
