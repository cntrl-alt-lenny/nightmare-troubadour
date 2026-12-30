/* Ov020_ResolveTriangleEcstasySpark: nested loop outer=0..1, inner=0..4; if
 * Ov020_EffectStillFitsSlot(effect,outer,inner), forward to
 * Ov020_TryAddSlotEffect(effect,outer,inner,effect->id,2,0). Afterward, always
 * notify Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0). Returns 0. */
#include "../game/ov020_effect.h"
#include "../game/ov020_effects.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveTriangleEcstasySpark(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int outer, inner;

    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner < 5; inner++) {
            if (Ov020_EffectStillFitsSlot(effect, outer, inner) != 0) {
                Ov020_TryAddSlotEffect(effect, outer, inner, effect->id, 2, 0);
            }
        }
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
