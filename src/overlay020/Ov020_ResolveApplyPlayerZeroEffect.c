#include "game/ov020_slot_effects.h"
#include "game/ov020_resolve.h"

int Ov020_ResolveApplyPlayerZeroEffect(Ov020Effect *effect) {
    Ov020_QueueAddPlayerEffect(0, effect->id, 1, 0);
    return 0;
}
