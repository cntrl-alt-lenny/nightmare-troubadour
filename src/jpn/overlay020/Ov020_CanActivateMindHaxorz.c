#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

typedef unsigned short u16;
int Ov020_CanActivateMindHaxorz(Ov020Effect *self, Ov020Effect *unusedContext) {
    int v = (int)gOv020_HandCounts[(1 - self->player) & 1].value;
    return v != 0 ? 2 : 1;
}
