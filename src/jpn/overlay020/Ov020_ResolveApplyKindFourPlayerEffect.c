#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveApplyKindFourPlayerEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 4, 0);
    return 0;
}
