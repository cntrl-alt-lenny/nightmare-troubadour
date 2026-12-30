#include "../game/ov020_effect.h"

extern int func_ov020_021c11b0(int a);

int Ov020_AiUsesInfernoFireBlast(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return func_ov020_021c11b0(1 - effect->player) > 0;
}
