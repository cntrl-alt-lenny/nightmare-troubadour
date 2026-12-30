/* Return 2 when two friendly slots and one opposing slot qualify, otherwise zero. */

#include "../game/ov020_effect.h"

int Ov020_CanActivateTwoProngedAttack(Ov020Effect *self, Ov020Effect *unusedContext) {
    int n = Ov020_CountFittingSlotsOf(self, self->player);
    if (n < 2) return 0;
    {
        int m = Ov020_CountFittingSlotsOf(self, 1 - self->player);
        return m < 1 ? 0 : 2;
    }
}
