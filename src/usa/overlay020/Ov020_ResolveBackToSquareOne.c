#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"

int Ov020_ResolveBackToSquareOne(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_ReturnSlotToDeck(effect, player, slot);
        }
    }
    return 0;
}
