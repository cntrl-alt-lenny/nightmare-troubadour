#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_prediction.h"

int Ov020_AiIsBehindOrHasPriorityTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_AiCompareBoards(effect->player) < 0) {
        return 1;
    }
    return Ov020_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0;
}
