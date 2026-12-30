#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateFrontlineBase(Ov020Effect *self, Ov020Effect *arg) {
    int n = Ov020_CanActivateOncePerTurn(self, arg);
    if (n == 0) return 0;
    return Ov020_CanActivateSummonFromHandList(self, arg);
}
