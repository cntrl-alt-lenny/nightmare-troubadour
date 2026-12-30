#include "game/ov020_effect.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_duel.h"
typedef unsigned short u16;

int Ov020_CanActivateSecretBarrel(Ov020Effect *self) {
    int r = Ov020_CountFieldCardsIncludingBattle(1 - self->player);
    int t = (int)gOv020_Duel.players[(1 - self->player) & 1].handCount;
    return (t + r) > 0;
}
