#include "../game/ov020_slot_effects.h"
#include "../game/ov020_resolve.h"

int Ov020_ResolveApplyEffectToOpponent(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 17, 0);
    return 0;
}
