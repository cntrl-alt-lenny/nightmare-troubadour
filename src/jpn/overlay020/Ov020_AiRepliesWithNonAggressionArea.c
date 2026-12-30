#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiRepliesWithNonAggressionArea(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    if (Ov020_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0) {
        return 0;
    }
    return func_ov020_021c1c68(1 - effect->player) < 2;
}
