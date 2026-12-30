#include "game/ov020_effect_steps.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_resolve_moves.h"

int Ov020_ResolveReturnTargetToHand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int packed;
    int player;
    int slot;

    if (Ov020_IsTargetStillThere(effect, 0, &packed)) {
        player = packed & 0xff;
        slot = ((unsigned short)packed >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
            Ov020_ReturnSlotToHand(effect, player, slot);
        }
    }
    return 0;
}
