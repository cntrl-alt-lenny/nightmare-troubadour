#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

int func_ov020_021ff2e8(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = (u8)location;
        int slot = (u8)((u16)location >> 8);

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 1, effect->player);
        }
    }
    return 0;
}
