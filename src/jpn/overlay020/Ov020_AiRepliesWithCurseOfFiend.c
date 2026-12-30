#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiRepliesWithCurseOfFiend(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return func_ov020_021c1c68(effect->player) == 0;
}
