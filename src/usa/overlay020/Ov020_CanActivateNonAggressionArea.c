#include "../game/ov020_turn_view.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateNonAggressionArea(Ov020Effect *p, Ov020Effect *q) {
    if (data_ov020_0227fc6c.turnPlayer != p->player) {
        return 0;
    }
    if (data_ov020_0227fc6c.phase != 1) {
        return 0;
    }
    return Ov020_CanActivateWithDiscardCost(p, q);
}
