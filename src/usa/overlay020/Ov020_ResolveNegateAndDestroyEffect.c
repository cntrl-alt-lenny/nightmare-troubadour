#include "../game/ov020_effect.h"

extern void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int func_ov020_021d5910(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    func_ov020_021d5910(effect, previous->player, previous->slot);
    return 0;
}
