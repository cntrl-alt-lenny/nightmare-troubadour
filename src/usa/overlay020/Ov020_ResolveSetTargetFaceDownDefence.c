#include "../game/ov020_effect.h"

extern void func_ov020_021d38a0(int player, int slot, u16 id, int opposing);

int Ov020_ResolveSetTargetFaceDownDefence(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            func_ov020_021d38a0(player, slot, effect->id, player != effect->player);
        }
    }
    return 0;
}
