#include "../game/ov020_ai.h"
#include "../game/ov020_ai_event.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_prediction.h"
#include "../game/ov020_slot_stats.h"

int Ov020_AiShouldEquipOpposingMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;

    if (Ov020_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    target = Ov020_AiPickEquipTarget(effect, 1 - effect->player, -1, 0);
    if (target >= 0 && Ov020_GetSlotAttack(1 - effect->player, target) >= 1300) {
        return 1;
    }
    return 0;
}
