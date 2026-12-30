#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_costs.h"

typedef unsigned short u16;
int Ov020_CanActivateDiscardSpellOnce(Ov020Effect *self, Ov020Effect *arg) {
    if (Ov020_HasDiscardCostCards(self->player, 1, self->copy, 0, 1) == 0) return 0;
    return Ov020_CanActivateOncePerTurn(self, arg);
}
