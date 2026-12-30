#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_turn_view.h"

int func_ov020_0220cbb0(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot, effect->id,
                    (u16)(((u8)(data_ov020_0227fc6c.turnPlayer != effect->player) << 4) | 1),
                    effect->player);
        }
    }
    return 0;
}
