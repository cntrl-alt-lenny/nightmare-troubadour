/* Ov020_CanActivateMonsterRelief: family 3 sibling. */
#include "../game/ov020_chain.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateMonsterRelief(Ov020Effect *self, Ov020Effect *arg) {
    if (Ov020_CanActivateOnOpposingAttack(self, arg) == 0) return 0;
    return Ov020_CanActivateSummonFromHandList(self, arg) != 0;
}
