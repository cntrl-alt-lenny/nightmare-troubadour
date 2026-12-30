#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

int Ov020_ResolveMaskOfDispel(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2
            + Ov020_GetSlot(effect->player, effect->slot)->card.player) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        /* The original makes this call and ignores its result. */
        Ov020_GetSlot(player, slot);
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 6, 0);
            return 0;
        }
    }
    return 0;
}
