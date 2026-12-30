#include "game/ov020_effect_steps.h"
#include "game/ov020_effects.h"
#include "game/ov020_resolve.h"

int Ov020_ResolveMarkFittingMonsterSlots(Ov020Effect *effect) {
    int outer, inner;

    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner <= 4; inner++) {
            if (Ov020_EffectStillFitsSlot(effect, outer, inner) != 0) {
                Ov020_TryAddSlotEffect(effect, outer, inner, effect->id, 3, 0);
            }
        }
    }
    return 0;
}
