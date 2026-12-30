#include "../game/ov020_ai.h"
#include "../game/ov020_prediction.h"

int Ov020_AiAcceptsEquipOnStrongMonster(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov020_AiHasEquipTargetWithAtLeast1300Attack(effect, previous) != 0) {
            return 1;
        }
    }
    return 0;
}
