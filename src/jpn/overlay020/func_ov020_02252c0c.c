#include "../game/ov020_effect.h"

extern int func_ov020_021c11b0(int a);

int func_ov020_02252c0c(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opposingCount = func_ov020_021c11b0(1 - effect->player);

    return opposingCount > func_ov020_021c11b0(effect->player);
}
