#include "game/ov020_effect.h"

extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int func_ov020_022015e8(Ov020Effect *effect) {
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
