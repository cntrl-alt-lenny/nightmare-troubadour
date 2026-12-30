#include "game/ov020_effect.h"

extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveSoulExchange(Ov020Effect *effect) {
    Ov020_QueueSetPlayerFlag(effect->player, 0x12, 1);
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);

        Ov020_QueueAddSlotEffect(target & 0xff, ((u16)target >> 8) & 0xff, effect->id, 1,
                effect->player);
    }
    return 0;
}
