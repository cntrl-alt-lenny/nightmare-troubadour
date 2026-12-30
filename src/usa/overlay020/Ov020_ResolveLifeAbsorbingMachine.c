#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effects.h"

int Ov020_ResolveLifeAbsorbingMachine(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_FindSlotNodeWhere(effect->player, PLAYER_EFFECTS, Ov020_QueueHalfLifePointCostRefund, effect);
    return 0;
}
