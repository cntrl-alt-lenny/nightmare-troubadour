#include "../game/ov020_effect.h"
#include "../game/ov020_costs.h"

typedef unsigned short u16;

int Ov020_CanActivateFinalDestiny(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_HasDiscardCostCards(self->player, 5, self->copy, 0, 0) != 0;
}
