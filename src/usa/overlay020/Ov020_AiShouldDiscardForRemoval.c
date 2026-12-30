#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_prediction.h"

int Ov020_AiShouldDiscardForRemoval(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    if (Ov020_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0) {
        return 1;
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
