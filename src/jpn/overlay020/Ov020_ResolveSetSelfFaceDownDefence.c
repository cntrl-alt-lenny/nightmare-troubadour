#include "../game/ov020_effect.h"

extern void func_ov020_021d36d8(int player, int slot, u16 id, int opposing);

int Ov020_ResolveSetSelfFaceDownDefence(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    func_ov020_021d36d8(effect->player, effect->slot, effect->id, 0);
    return 0;
}
