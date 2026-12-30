#include "game/ov020_effect_steps.h"
#include "game/ov020_piles.h"
#include "game/ov020_queue.h"

/* The other player gains the life points only if the draw worked. */
int Ov020_ResolveUpstartGoblin(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_QueueEffectDraw(effect->player, 1) != 0) {
        Ov020_QueueGainLifePoints(1 - effect->player, 1000);
    }
    return 0;
}
