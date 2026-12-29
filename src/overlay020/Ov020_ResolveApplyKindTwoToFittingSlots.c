#include "game/ov020_effect_steps.h"
#include "game/ov020_effects.h"
#include "game/ov020_resolve.h"

int Ov020_ResolveApplyKindTwoToFittingSlots(Ov020Effect *effect) {
    int j;

    for (j = 0; j < 2; j++) {
        int i;
        for (i = 0; i < 5; i++) {
            if (Ov020_EffectStillFitsSlot(effect, j, i) != 0) {
                unsigned short effectId = effect->id;
                Ov020_TryAddSlotEffect(effect, j, i, effectId, 2, 0);
            }
        }
    }
    return 0;
}
