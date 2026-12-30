#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

int Ov020_CanActivateMinorGoblinOfficial(Ov020Effect *self, Ov020Effect *unusedContext) {
    int v = gOv020_Duel.players[(1 - self->player) & 1].lifePoints;
    return v <= 0xbb8;
}
