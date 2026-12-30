#include "../game/ov020_effect.h"
#include "../game/ov020_summon.h"

int Ov020_ResolveChangeTargetPosition(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int location = Ov020_GetTargetSlot(effect, 0);
        Ov020_TryChangePosition(effect, location & 0xff, ((unsigned short)location >> 8) & 0xff, 0,
                0);
    }
    return 0;
}
