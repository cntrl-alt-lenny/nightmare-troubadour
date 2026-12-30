#include "../game/ov020_effect.h"

extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);

int Ov020_CanActivateShareThePain(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountTributableMonstersExcept(effect->player, -1) == 0) {
        return 0;
    }
    return Ov020_CountTributableMonstersExcept(1 - effect->player, -1) != 0;
}
