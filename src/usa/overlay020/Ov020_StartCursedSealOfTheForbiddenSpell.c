#include "../game/ov020_effect.h"
#include "../game/ov020_request.h"

int Ov020_StartCursedSealOfTheForbiddenSpell(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_RequestDiscardAsCost(self->player, 1, 0, 1);
    return 1;
}
