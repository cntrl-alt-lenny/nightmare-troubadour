#include "../game/ov020_effect.h"

extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int func_ov020_02203a98(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;
    int mask = 0;
    int i;

    for (i = 0; i < effect->choiceCount; i++) {
        if (Ov020_IsTargetStillThere(effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;
            if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
                if (Ov020_CanEffectDestroySlot(effect, player, slot, 1) != 0) {
                    mask |= 1 << (slot + (player << 4));
                }
            }
        }
    }
    Ov020_DestroySlots(effect, mask);
    return 0;
}
