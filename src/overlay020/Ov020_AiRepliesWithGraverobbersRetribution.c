#include "game/ov020_effect.h"

extern int func_ov020_021c536c(int player);

int Ov020_AiRepliesWithGraverobbersRetribution(Ov020Effect *effect) {
    return func_ov020_021c536c(1 - effect->player);
}
