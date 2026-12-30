#include "game/ov020_effect.h"

extern void func_ov020_021dc4ac(int player, int count);

int Ov020_StartRemoveThreeFromDeckTop(Ov020Effect *effect) {
    func_ov020_021dc4ac(effect->player, 3);
    return 1;
}
