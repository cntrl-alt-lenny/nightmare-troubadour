#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"
#include "../game/ov020_prediction.h"
#include "../game/ov020_slot_stats.h"

int Ov020_AiHasEquipTargetWithAtLeast1300Attack(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot = Ov020_AiPickEquipTarget(effect, effect->player, -1, 0);

    if (slot >= 0) {
        if (Ov020_GetSlotAttack(effect->player, slot) >= 1300) {
            return 1;
        }
    }
    return 0;
}
