#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

int Ov020_CanActivateTrapDustshoot(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return gOv020_HandCounts[(1 - effect->player) & 1].value >= 4;
}
