#include "../game/ov020_effect.h"
#include "../game/ov020_card_search.h"

int Ov020_CanActivateDealOfPhantom(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_CountMonstersInGrave(self->player) > 0;
}
