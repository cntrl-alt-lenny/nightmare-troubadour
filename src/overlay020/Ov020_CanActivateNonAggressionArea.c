#include "game/ov020_effect.h"
#include "game/ov020_duel.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateNonAggressionArea(Ov020Effect *p, Ov020Effect *q) {
    if (gOv020_Duel.turnPlayer != p->player) {
        return 0;
    }
    if (gOv020_Duel.phase != 1) {
        return 0;
    }
    return Ov020_CanActivateWithDiscardCost(p, q);
}
