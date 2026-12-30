#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesShareThePain(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int n = func_ov020_021c1c68(1 - effect->player);

    return n < func_ov020_021c1c68(effect->player);
}
