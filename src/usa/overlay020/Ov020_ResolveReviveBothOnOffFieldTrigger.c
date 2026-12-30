#include "../game/ov020_effect_steps.h"
#include "../game/ov020_resolve_summon.h"

/* Only the off-field trigger of the card does anything. */
int Ov020_ResolveReviveBothOnOffFieldTrigger(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        return 0;
    }
    return Ov020_ResolveReviveForBothPlayers(effect, previous);
}
