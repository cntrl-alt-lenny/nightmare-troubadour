#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"
#include "../game/ov020_turn.h"

int Ov020_ResolveApplyTurnPlayerEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(TURN.turnPlayer, effect->id, 1, 0);
    return 0;
}
