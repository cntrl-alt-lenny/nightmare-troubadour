#include "game/ov020_effect_steps.h"
#include "game/ov020_choose_targets.h"

int Ov020_ChooseUnionEquipTarget(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->slot > LAST_MONSTER_SLOT) {
        return 1;
    }
    return Ov020_ChooseEquipTarget(effect, previous);
}
