#include "game/ov020_effect_steps.h"
#include "game/ov020_choose_targets.h"

/* The slot fits the effect and has not been chosen yet. */
int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot) {
    if (Ov020_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov020_HasChosenSlot(effect, player, slot) == 0;
}
