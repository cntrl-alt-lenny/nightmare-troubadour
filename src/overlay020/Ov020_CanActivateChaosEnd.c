#include "game/ov020_effect.h"
#include "game/ov020_player_fields.h"

int Ov020_CanActivateChaosEnd(Ov020Effect *effect) {
    return gOv020_RemovedCounts[effect->player & 1].value >= 7;
}
