#include "../game/ov020_slot_stats.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void Ov020_QueueSwapSlots(int player, u16 first, u16 second);

int Ov020_ResolveSwapControlWithTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = effect->player;
        int slot = effect->slot;
        int other = target & 0xff;
        int otherSlot = ((u16)target >> 8) & 0xff;

        if (player != other && Ov020_CanChangeControl(player, slot, effect->id) != 0
                && Ov020_CanChangeControl(other, otherSlot, effect->id) != 0) {
            Ov020_QueueRemoveSlotEffect(player, slot, effect->id, 1);
            Ov020_QueueRemoveSlotEffect(other, otherSlot, effect->id, 1);
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 5, other);
            Ov020_QueueAddSlotEffect(other, otherSlot, effect->id, 5, player);
            Ov020_QueueSwapSlots(player, (u16)((u8)player | ((u8)slot << 8)),
                    (u16)((u8)other | ((u8)otherSlot << 8)));
        }
    }
    return 0;
}
