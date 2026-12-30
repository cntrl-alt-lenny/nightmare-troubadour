#include "game/ov020_shared.h"

extern void func_ov020_021d43d0(int player, int slot, int copy);
extern int func_ov020_021d79cc(Ov020_021d79cc *effect, int player, int slot);

int func_ov020_0220140c(Ov020_021d79cc *effect) {
    Ov020_021d79ccPart14 *summon = &effect->summon;

    if (effect->effectNegated) {
        return 0;
    }
    func_ov020_021d43d0(summon->player, summon->slot, summon->copy);
    func_ov020_021d79cc(effect, summon->player, summon->slot);
    return 0;
}
