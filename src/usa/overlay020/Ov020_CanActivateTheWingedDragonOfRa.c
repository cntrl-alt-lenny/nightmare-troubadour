#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

int Ov020_CanActivateTheWingedDragonOfRa(Ov020Effect *self, Ov020Effect *unusedContext) {
    int v = gOv020_Duel.players[self->player & 1].lifePoints;
    return v > 1 ? 2 : 1;
}
