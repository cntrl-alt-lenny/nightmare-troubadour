#include "../game/ov020_effect.h"

extern void func_ov020_021da228(int player, int count);

int Ov020_StartRemoveThreeFromDeckTop(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    func_ov020_021da228(effect->player, 3);
    return 1;
}
