#include "../game/ov020_effect.h"

extern void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov020_StartReturnOfTheDoomed(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_RequestDiscardAsCost(self->player, 1, 1, 0);
    return 1;
}
