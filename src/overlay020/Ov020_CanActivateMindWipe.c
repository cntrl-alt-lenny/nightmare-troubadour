#include "game/ov020_field.h"

int Ov020_CanActivateMindWipe(Ov020Effect *effect) {
    int handCount = DUEL.players[(1 - effect->player) & 1].handCount;
    int allowed = 0;

    if (handCount == 0) {
        return allowed;
    }
    if ((unsigned)handCount <= 3) {
        allowed = 1;
    }
    return allowed;
}
