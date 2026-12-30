#include "../game/ov020_effect.h"
#include "../game/ov020_choose_targets.h"
#include "../game/ov020_queue.h"

int Ov020_ResolveOfferingsToTheDoomed(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_TryDestroyFirstTarget(effect);
    Ov020_QueueSetPlayerFlag(effect->player, 0, 1);
    return 0;
}
