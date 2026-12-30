#include "game/ov020_effect.h"
#include "game/ov020_summon_rules.h"

int Ov020_CanActivateLevelUp(Ov020Effect *self) {
    return Ov020_CanSpecialSummon(self->player) != 0;
}
