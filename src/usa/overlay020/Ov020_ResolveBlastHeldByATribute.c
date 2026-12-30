#include "../game/ov020_chain.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_events.h"
#include "../game/ov020_leave_field.h"

int Ov020_ResolveBlastHeldByATribute(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int mask;

    Ov020_BeginEventGroup();
    mask = Ov020_GetFittingSlots(effect);
    if (Ov020_DestroySlots(effect, mask) != 0) {
        Ov020_DealEffectDamage(effect, 1 - effect->player, 1000);
    }
    Ov020_EndEventGroup();
    return 0;
}
