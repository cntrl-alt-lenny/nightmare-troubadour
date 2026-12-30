#include "game/ov020_duel.h"
#include "game/ov020_effect.h"

typedef unsigned short u16;
int Ov020_CanActivateMindHaxorz(Ov020Effect *self) {
    int v = (int)gOv020_Duel.players[(1 - self->player) & 1].handCount;
    return v != 0 ? 2 : 1;
}
