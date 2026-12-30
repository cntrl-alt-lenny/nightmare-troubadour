#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_costs.h"

typedef unsigned short u16;

int Ov020_CanActivateDiscardSpellOrPlay(Ov020Effect *self, Ov020Effect *unused1) {
    if (Ov020_HasDiscardCostCards(self->player, 1, self->copy, 0, 1) != 0) return 2;
    return self->category == 0;
}
