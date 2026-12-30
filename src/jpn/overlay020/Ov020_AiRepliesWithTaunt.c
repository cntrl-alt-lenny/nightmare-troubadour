#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_prediction.h"

int Ov020_AiRepliesWithTaunt(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_AiCompareBoards(effect->player) < 0) {
        return 0;
    }
    return func_ov020_021c1c68(effect->player) > 1;
}
