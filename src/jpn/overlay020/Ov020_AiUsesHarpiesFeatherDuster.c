#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesHarpiesFeatherDuster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return func_ov020_021c11b0(1 - effect->player) > 1;
}
