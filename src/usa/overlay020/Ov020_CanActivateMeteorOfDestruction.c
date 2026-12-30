#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

int Ov020_CanActivateMeteorOfDestruction(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return gOv020_Duel.players[(1 - effect->player) & 1].lifePoints > 3000;
}
