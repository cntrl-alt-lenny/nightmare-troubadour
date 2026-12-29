#include "game/ov020_effect_steps.h"
#include "game/ov020_activation_summon.h"
#include "game/ov020_summon_rules.h"

int Ov020_CanActivateSummonFromDeckOrList(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov020_CanActivateWithDeckOrListEntry(effect, previous);
}
