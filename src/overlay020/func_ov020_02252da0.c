#include "game/ov020_effect.h"

extern int Ov020_AiAcceptsFieldDuplicate(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_AiHasEquipTargetWithAtLeast1300Attack(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int func_ov020_02252da0(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (Ov020_AiHasEquipTargetWithAtLeast1300Attack(effect, previous) != 0) {
            return 1;
        }
    }
    return 0;
}
