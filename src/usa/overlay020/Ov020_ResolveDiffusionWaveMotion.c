#include "../game/ov020_slot_effects.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

int Ov020_ResolveDiffusionWaveMotion(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 2, 1);
            Ov020_QueueAddPlayerEffect(player, effect->id, 1, 0);
        }
    }
    return 0;
}
