#include "../game/ov020_slot_effects.h"
#include "../game/ov020_resolve.h"

int Ov020_ResolveApplyOpponentEffectWithValue(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 1, effect->targets[2]);
    return 0;
}
