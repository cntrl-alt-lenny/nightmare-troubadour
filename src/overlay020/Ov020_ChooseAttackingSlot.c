#include "game/ov020_effect_steps.h"
#include "game/ov020_battle.h"
#include "game/ov020_choose_targets.h"

int Ov020_ChooseAttackingSlot(Ov020Effect *effect) {
    Ov020_AddTarget(effect, BATTLE.player, BATTLE.slot);
    return 1;
}
