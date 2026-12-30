#include "../game/ov020_effect.h"
#include "../game/ov020_summon_rules.h"

/* Shared by Multiply, Level Up!. */
int Ov020_CanActivateLevelUp(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_CanSpecialSummon(self->player) != 0;
}
