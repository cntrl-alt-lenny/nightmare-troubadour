#include "game/ov020_effect.h"

extern void Ov020_DisableSlotCopyAndShowNegation(int player, int slot, int copy);
extern int func_ov020_021d79cc(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveNegateAndDestroySummon(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020SummonEvent *summon = &effect->detail.summon;

    if (effect->effectNegated) {
        return 0;
    }
    Ov020_DisableSlotCopyAndShowNegation(summon->player, summon->slot, summon->copy);
    func_ov020_021d79cc(effect, summon->player, summon->slot);
    return 0;
}
