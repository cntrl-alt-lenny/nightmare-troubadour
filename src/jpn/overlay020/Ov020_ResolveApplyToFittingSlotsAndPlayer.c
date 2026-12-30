#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effects.h"

int Ov020_ResolveApplyToFittingSlotsAndPlayer(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov020_EffectStillFitsSlot(effect, i, j) == 0) {
                continue;
            }
            if (Ov020_SlotHasEffect(i, j, effect->id) != 0) {
                continue;
            }
            Ov020_TryAddSlotEffect(effect, i, j, effect->id, 2, 0);
        }
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
