#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_resolve_moves.h"

int Ov020_ResolveReturnTargetToDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_IsTargetStillThere(effect, 0, 0)) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
            Ov020_ReturnSlotToDeck(effect, player, slot);
        }
    }
    return 0;
}
