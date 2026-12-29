#include "game/ov020_effect_steps.h"
#include "game/ov020_queue.h"
#include "game/ov020_resolve_moves.h"

int Ov020_ResolveSkipOpponentDraw(Ov020Effect *effect) {
    Ov020_QueueSetPlayerFlag(1 - effect->player, 0, 1);
    return 0;
}
