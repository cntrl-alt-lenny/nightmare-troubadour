#include "../game/ov020_effect.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveMillOneOpponentCard(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_SendDeckTopToGrave(1 - self->player, 1, 1);
    return 0;
}
