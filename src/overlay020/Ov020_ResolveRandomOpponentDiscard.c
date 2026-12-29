#include "game/ov020_effect_steps.h"
#include "game/ov020_request.h"
#include "game/ov020_resolve_moves.h"

int Ov020_ResolveRandomOpponentDiscard(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_RequestRandomDiscard(1 - effect->player, 1, 1);
    return 0;
}
